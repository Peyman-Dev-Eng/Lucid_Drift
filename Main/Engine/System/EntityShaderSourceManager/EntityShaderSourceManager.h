// Copyright (c) 2026 Peyman
//
// Lucid Drift — source code
// SPDX-License-Identifier: MIT
//
// MIT permission summary:
// You may use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of this software, including for commercial purposes.
// When distributing copies or substantial portions, include the complete
// copyright and permission notice from LICENSE.
//
// Additional project requirements for redistribution:
// - Preserve attribution to Lucid Drift and its original author, Peyman.
// - Clearly identify modified versions and the party responsible for them;
//   do not present them as official releases or imply original-author approval.
//
// This software is provided "AS IS", without warranty. The full license
// contains the complete warranty and liability disclaimer.
//
// This header is a guide, not the complete legal terms. Read LICENSE and
// ADDITIONAL-TERMS.md for the full conditions, especially before redistribution.

#ifndef LUCID_DRIFT_ENTITY_SHADER_SOURCE_MANAGER_H
#define LUCID_DRIFT_ENTITY_SHADER_SOURCE_MANAGER_H
#include <string>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace LDDrift
{
    struct EntityShaderSource
    {
        std::uint64_t ID;
        std::optional<std::filesystem::path> VertexShaderSourceLocation = std::nullopt;
        std::optional<std::filesystem::path> FragmentShaderSourceLocation = std::nullopt;
        std::optional<std::string> VertexShaderSource = std::nullopt;
        std::optional<std::string> FragmentShaderSource = std::nullopt;
    };

    enum class ShaderSourceType : std::uint8_t
    {
        VertexShader,
        FragmentShader
    };

    class EntityShaderSourceManager
    {
    private:
        std::pmr::vector<EntityShaderSource> sources;
        using DeferenceType = std::pmr::vector<EntityShaderSource>::difference_type;

    private:
        [[nodiscard]] std::optional<std::size_t> FindEntityShaderSource(const std::uint64_t id) const;
        [[nodiscard]] static bool IsNullShaderSource(const EntityShaderSource& source);

    public:
        EntityShaderSourceManager();
        ~EntityShaderSourceManager();
        void AddShaderSource(const EntityShaderSource& entityShaderSource);
        void RemoveShaderSource(const std::uint64_t id);
        void RemoveShaderSource(const std::uint64_t id, const ShaderSourceType& type);
        void Reset();
        std::optional<std::string> GetShaderSource(const std::uint64_t id, const ShaderSourceType& type);
        [[nodiscard]] bool IsUseVertexShader(const std::uint64_t id) const;
        [[nodiscard]] bool IsUseFragmentShader(const std::uint64_t id) const;
        [[nodiscard]] std::optional<std::filesystem::path> GetShaderSourceLocation(const std::uint64_t id, const ShaderSourceType& ShaderType) const;
    };
}

#endif
