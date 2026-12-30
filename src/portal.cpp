#include "GpO.h"
#include "portal.h"
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <cstddef>
#include <vector>

namespace portal {
    namespace {
        GLuint prog_portal = 0;
        GLuint portal_VAO = 0;
        GLuint portal_VBO = 0;
        GLuint concept_program = 0;
        GLuint concept_vao = 0;
        GLuint concept_vbo = 0;

        struct ShapeVertex {
            float px, py, pz;
            float nx, ny, nz;
        };

        #define GLSL(src) "#version 330 core\n" #src

        const char* vertex_portal = GLSL(
            layout(location = 0) in vec2 pos;
            layout(location = 1) in vec2 uv;

            out vec2 UV;

            uniform mat4 MVP;

            void main() {
                gl_Position = MVP * vec4(pos.x, pos.y, 0.0, 1.0);
                UV = uv;
            }
        );

        const char* fragment_portal = GLSL(
        in vec2 UV;
        out vec4 outputColor;

        uniform float time;
        uniform float appear_t;

        float hash(vec2 p) {
            return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
        }
        float noise(vec2 p) {
            vec2 i = floor(p);
            vec2 f = fract(p);
            f = f * f * (3.0 - 2.0 * f);
            float a = hash(i);
            float b = hash(i + vec2(1.0, 0.0));
            float c = hash(i + vec2(0.0, 1.0));
            float d = hash(i + vec2(1.0, 1.0));
            return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
        }

        void main() {
            // Coordenadas centradas
            vec2 p = UV * 2.0 - 1.0;

            if (abs(p.x) > appear_t || abs(p.y) > appear_t) discard;

            // Coordenadas polares para el remolino
            float r = length(p);
            float angle = atan(p.y, p.x);

            // Dos espirales que rotan en sentidos opuestos
            float swirl1 = sin(angle * 5.0 + time * 1.8 - r * 6.0);
            float swirl2 = sin(angle * 3.0 - time * 1.2 + r * 4.0);
            float swirl  = (swirl1 + swirl2) * 0.5;

            // Ruido en coordenadas polares 
            vec2 polarUV = vec2(angle / 6.2831853 + time * 0.06,
                                r * 1.5 - time * 0.25);
            float n = noise(polarUV * 8.0);

            // Paleta oscura
            vec3 colorBlack  = vec3(0.01, 0.00, 0.03);
            vec3 colorPurple = vec3(0.18, 0.05, 0.40);
            vec3 colorBlue   = vec3(0.35, 0.25, 0.90);

            // Mezcla guiada por el swirl + ruido
            float t1 = swirl * 0.5 + 0.5;
            float t2 = clamp(t1 + (n - 0.5) * 0.4, 0.0, 1.0);
            vec3 col = mix(colorBlack, colorPurple, t2);
            col = mix(col, colorBlue, smoothstep(0.65, 1.0, t2));

            float vignette = 1.0 - smoothstep(0.5, 1.4, r);
            col *= mix(0.25, 1.0, vignette);

            // Núcleo brillante con pulso
            float pulse = 0.85 + 0.15 * sin(time * 2.5);
            float core  = exp(-r * 2.5) * 0.45 * pulse;
            col += colorBlue * core;

            // alpha = 1
            outputColor = vec4(col, 1.0);
        }
    );

        const char* vertex_concept = GLSL(
            layout(location = 0) in vec3 position;
            layout(location = 1) in vec3 normal;
            uniform mat4 MVP;
            uniform mat4 M;
            out vec3 worldNormal;
            void main() {
                gl_Position = MVP * vec4(position, 1.0);
                worldNormal = mat3(M) * normal;
            }
        );

        const char* fragment_concept = GLSL(
            in vec3 worldNormal;
            out vec4 outputColor;
            uniform vec4 color;
            uniform float time;
            uniform int useLighting;
            void main() {
                float illumination = 1.0;
                if (useLighting != 0) {
                    vec3 N = normalize(worldNormal);
                    vec3 L = normalize(vec3(-0.35, 0.82, 0.44));
                    illumination = 0.28 + 0.72 * max(dot(N, L), 0.0);
                }
                float pulse = 0.92 + 0.08 * sin(time * 2.4);
                outputColor = vec4(color.rgb * illumination * pulse, color.a);
            }
        );

        ShapeVertex make_vertex(vec3 position, vec3 normal) {
            return {position.x, position.y, position.z, normal.x, normal.y, normal.z};
        }

        void init_concept_renderer() {
            const GLuint vertex_id = compilar_shader(vertex_concept, GL_VERTEX_SHADER);
            const GLuint fragment_id = compilar_shader(fragment_concept, GL_FRAGMENT_SHADER);
            concept_program = glCreateProgram();
            glAttachShader(concept_program, vertex_id);
            glAttachShader(concept_program, fragment_id);
            glLinkProgram(concept_program);
            check_errores_programa(concept_program);
            glDetachShader(concept_program, vertex_id);
            glDeleteShader(vertex_id);
            glDetachShader(concept_program, fragment_id);
            glDeleteShader(fragment_id);

            glGenVertexArrays(1, &concept_vao);
            glGenBuffers(1, &concept_vbo);
            glBindVertexArray(concept_vao);
            glBindBuffer(GL_ARRAY_BUFFER, concept_vbo);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex),
                reinterpret_cast<void*>(offsetof(ShapeVertex, px)));
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex),
                reinterpret_cast<void*>(offsetof(ShapeVertex, nx)));
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glBindVertexArray(0);
        }

        void draw_concept_shape(const std::vector<ShapeVertex>& vertices, GLenum primitive,
            const mat4& model, const mat4& projection_view, vec4 color, float time,
            bool use_lighting) {
            if (vertices.empty()) return;
            const mat4 mvp = projection_view * model;
            glUseProgram(concept_program);
            glUniformMatrix4fv(glGetUniformLocation(concept_program, "MVP"), 1, GL_FALSE,
                &mvp[0][0]);
            glUniformMatrix4fv(glGetUniformLocation(concept_program, "M"), 1, GL_FALSE, &model[0][0]);
            glUniform4f(glGetUniformLocation(concept_program, "color"), color.r, color.g, color.b, color.a);
            glUniform1f(glGetUniformLocation(concept_program, "time"), time);
            glUniform1i(glGetUniformLocation(concept_program, "useLighting"), use_lighting ? 1 : 0);
            glBindVertexArray(concept_vao);
            glBindBuffer(GL_ARRAY_BUFFER, concept_vbo);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(ShapeVertex), vertices.data(), GL_STREAM_DRAW);
            glDrawArrays(primitive, 0, static_cast<GLsizei>(vertices.size()));
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glBindVertexArray(0);
        }

        void draw_exit_rune(vec3 portal_pos, float appear_t, float time, const mat4& P, const mat4& V) {
            const float radius = 1.05f * appear_t;
            const mat4 floor_model = translate(mat4(1.0f), vec3(portal_pos.x, -0.22f, portal_pos.z))
                * rotate(mat4(1.0f), -glm::half_pi<float>(), vec3(1.0f, 0.0f, 0.0f))
                * glm::scale(mat4(1.0f), vec3(radius, radius, 1.0f));
            const mat4 projection_view = P * V;

            // A translucent filled circle marks the unlocked exit on the floor.
            std::vector<ShapeVertex> disc;
            disc.reserve(50);
            disc.push_back(make_vertex(vec3(0.0f), vec3(0.0f, 0.0f, 1.0f)));
            for (int i = 0; i <= 48; ++i) {
                const float a = glm::two_pi<float>() * static_cast<float>(i) / 48.0f;
                disc.push_back(make_vertex(vec3(cos(a), sin(a), 0.0f), vec3(0.0f, 0.0f, 1.0f)));
            }
            draw_concept_shape(disc, GL_TRIANGLE_FAN, floor_model, projection_view,
                vec4(0.20f, 0.55f, 0.92f, 0.16f), time, false);

            // The loop and spokes form a restrained circular rune around the portal.
            std::vector<ShapeVertex> ring;
            ring.reserve(48);
            for (int i = 0; i < 48; ++i) {
                const float a = glm::two_pi<float>() * static_cast<float>(i) / 48.0f;
                ring.push_back(make_vertex(vec3(cos(a), sin(a), 0.002f), vec3(0.0f, 0.0f, 1.0f)));
            }
            draw_concept_shape(ring, GL_LINE_LOOP, floor_model, projection_view,
                vec4(0.45f, 0.72f, 1.0f, 0.90f), time, false);

            std::vector<ShapeVertex> spokes;
            spokes.reserve(32);
            for (int i = 0; i < 16; ++i) {
                const float a = glm::two_pi<float>() * static_cast<float>(i) / 16.0f;
                const vec3 direction(cos(a), sin(a), 0.004f);
                spokes.push_back(make_vertex(direction * 0.72f, vec3(0.0f, 0.0f, 1.0f)));
                spokes.push_back(make_vertex(direction, vec3(0.0f, 0.0f, 1.0f)));
            }
            draw_concept_shape(spokes, GL_LINES, floor_model, projection_view,
                vec4(0.68f, 0.80f, 1.0f, 0.78f), time, false);
        }

        void draw_portal_core_and_swirl(vec3 pos, float rot_y, float width, float height,
            float appear_t, float time, const mat4& P, const mat4& V) {
            const float rotation = rot_y + glm::half_pi<float>();
            const mat4 portal_model = translate(mat4(1.0f), pos)
                * rotate(mat4(1.0f), rotation, vec3(0.0f, 1.0f, 0.0f))
                * glm::scale(mat4(1.0f), vec3(width, height, 1.0f));
            const mat4 projection_view = P * V;

            // A thin animated strip follows the portal's existing swirl.
            std::vector<ShapeVertex> spiral;
            spiral.reserve(91);
            for (int i = 0; i <= 90; ++i) {
                const float t = static_cast<float>(i) / 90.0f;
                const float angle = t * glm::two_pi<float>() * 1.5f + time * 0.55f;
                const float r = 0.035f + 0.34f * t;
                spiral.push_back(make_vertex(vec3(r * cos(angle), r * sin(angle), 0.11f),
                    vec3(0.0f, 0.0f, 1.0f)));
            }
            draw_concept_shape(spiral, GL_LINE_STRIP, portal_model, projection_view,
                vec4(0.64f, 0.80f, 1.0f, 0.88f), time, false);

            // A lit, low-poly spherical core grows with the portal animation.
            const float sphere_radius = 0.30f * appear_t;
            const mat4 sphere_model = translate(mat4(1.0f), pos)
                * rotate(mat4(1.0f), rotation, vec3(0.0f, 1.0f, 0.0f))
                * translate(mat4(1.0f), vec3(0.0f, 0.0f, 0.14f))
                * glm::scale(mat4(1.0f), vec3(sphere_radius));
            constexpr int LATITUDE_BANDS = 12;
            constexpr int LONGITUDE_STEPS = 24;
            for (int band = 0; band < LATITUDE_BANDS; ++band) {
                std::vector<ShapeVertex> strip;
                strip.reserve((LONGITUDE_STEPS + 1) * 2);
                const float theta0 = glm::pi<float>() * static_cast<float>(band) / LATITUDE_BANDS;
                const float theta1 = glm::pi<float>() * static_cast<float>(band + 1) / LATITUDE_BANDS;
                for (int lon = 0; lon <= LONGITUDE_STEPS; ++lon) {
                    const float phi = glm::two_pi<float>() * static_cast<float>(lon) / LONGITUDE_STEPS;
                    const vec3 p0(sin(theta0) * cos(phi), cos(theta0), sin(theta0) * sin(phi));
                    const vec3 p1(sin(theta1) * cos(phi), cos(theta1), sin(theta1) * sin(phi));
                    strip.push_back(make_vertex(p0, p0));
                    strip.push_back(make_vertex(p1, p1));
                }
                draw_concept_shape(strip, GL_TRIANGLE_STRIP, sphere_model, projection_view,
                    vec4(0.30f, 0.72f, 1.0f, 0.90f), time, true);
            }
        }

    void crear_quad() {
        // Quad centrado en el origen, en plano XY local
        GLfloat quad_data[] = {
            -0.5f, -0.5f, 0.0f, 0.0f,
                0.5f, -0.5f, 1.0f, 0.0f,
                0.5f, 0.5f, 1.0f, 1.0f,
            -0.5f, -0.5f, 0.0f, 0.0f,
                0.5f, 0.5f, 1.0f, 1.0f,
            -0.5f, 0.5f, 0.0f, 1.0f
        };

        glGenBuffers(1, &portal_VBO);
        glBindBuffer(GL_ARRAY_BUFFER, portal_VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quad_data), quad_data, GL_STATIC_DRAW);

        glGenVertexArrays(1, &portal_VAO);
        glBindVertexArray(portal_VAO);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                                (void*)(2 * sizeof(float)));

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
} 

    void init() {
        GLuint VertexID = compilar_shader(vertex_portal, GL_VERTEX_SHADER);
        GLuint FragmentID = compilar_shader(fragment_portal, GL_FRAGMENT_SHADER);
        prog_portal = glCreateProgram();
        glAttachShader(prog_portal, VertexID);
        glAttachShader(prog_portal, FragmentID);
        glLinkProgram(prog_portal);
        check_errores_programa(prog_portal);
        glDetachShader(prog_portal, VertexID);
        glDeleteShader(VertexID);
        glDetachShader(prog_portal, FragmentID);
        glDeleteShader(FragmentID);

        crear_quad();
        init_concept_renderer();
    }

    void shutdown() {
        if (portal_VBO != 0) {
            glDeleteBuffers(1, &portal_VBO);
            portal_VBO = 0;
        }
        if (portal_VAO != 0) {
            glDeleteVertexArrays(1, &portal_VAO);
            portal_VAO = 0;
        }
        if (prog_portal != 0) {
            glDeleteProgram(prog_portal);
            prog_portal = 0;
        }
        if (concept_vbo != 0) {
            glDeleteBuffers(1, &concept_vbo);
            concept_vbo = 0;
        }
        if (concept_vao != 0) {
            glDeleteVertexArrays(1, &concept_vao);
            concept_vao = 0;
        }
        if (concept_program != 0) {
            glDeleteProgram(concept_program);
            concept_program = 0;
        }
    }

    void draw(vec3 pos, float rot_y, float width, float height,
          float appear_t, float time,
          mat4 P, mat4 V) {
    glUseProgram(prog_portal);

    mat4 M = translate(mat4(1.0f), pos)
           * rotate(mat4(1.0f),
                    rot_y + glm::pi<float>() * 0.5f,
                    vec3(0, 1, 0))
           * glm::scale(mat4(1.0f), vec3(width, height, 1.0f));

    transfer_mat4("MVP", P * V * M);
    transfer_float("time", time);
    transfer_float("appear_t", appear_t);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(portal_VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    if (appear_t > 0.02f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        draw_exit_rune(pos, appear_t, time, P, V);
        draw_portal_core_and_swirl(pos, rot_y, width, height, appear_t, time, P, V);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
}

vec3 compute_portal_center(vec3 door_pos) {
    return vec3(door_pos.x+0.2f, door_pos.y -0.2f, door_pos.z);
}
}
