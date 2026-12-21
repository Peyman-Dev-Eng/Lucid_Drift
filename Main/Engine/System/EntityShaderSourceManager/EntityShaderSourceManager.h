// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
