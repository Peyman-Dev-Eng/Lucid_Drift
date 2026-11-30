// Copyright (C) 2026 Peyman
//
// This file is part of Lucid Drift.
// Lucid Drift is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
// This software is distributed without any warranty.
// See the LICENSE file for the full license text.
// See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.

#ifndef LUCID_DRIFT_TEXTURE_RENDER_H
#define LUCID_DRIFT_TEXTURE_RENDER_H
#include <Actors/Texture/Texture.h>
#include <set>
#include <algorithm>
#include <VecPos2D.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Except.h>
#include <stdfloat>

namespace LDDrift
{
    class Core;

    class TextureRender final
    {
    private: // functions
        bool findTexture(const LDDrift::Actors::Texture* texture) const;
        void SetVertexShaderSource();
        void SetFragmentShaderSource();
        static GLuint Compile(GLenum type, const char* const shaderSource);
        void ReloadHowToReadDataFromGPU();

    private: // OpenGL
        const char* VertexShaderSource = "";
        const char* FragmentShaderSource = "";
        GLuint VAO = 0, VBO = 0;
        GLuint FragmentShader = 0;
        GLuint VertexShader = 0;
        GLuint program = 0;

        struct readDataFrom_GPU
        {
            std::size_t start;
            std::size_t count;
        };

        std::pmr::vector<readDataFrom_GPU> howToReadDataFromGPU;
        std::size_t lastIndexForStart = 0; // save last index for set next start index of texture

    private: // to render
        struct TEXTURE
        {
            int use_U_VIEW_PROJECTION;
            LDDrift::Actors::Texture* texture;
        };

        LDDrift::Core* core = nullptr;
        std::pmr::vector<TEXTURE> textures;

    public:
        TextureRender();
        ~TextureRender();
        void ReloadFromTextures();
        void DeleteTextures();
        void SetColorMultiplier(std::float32_t colorMultiplier) const;
        void SetCorePTR(LDDrift::Core* core_ptr);
        void Initialize();
        void RemoveTexture(const LDDrift::Actors::Texture* texture);
        void Render() const;
        void AddTexture(LDDrift::Actors::Texture* texture, const int& use_UVP);
        void SendToGPU();
        void SetViewMatrix(const glm::mat4& u_viewProjectionMatrix) const;
    };
}

#endif
