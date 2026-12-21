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

#include "EntityShaderSourceManager.h"

#include "Except.h"
#include "Logger.h"

LDDrift::EntityShaderSourceManager::EntityShaderSourceManager() = default;

LDDrift::EntityShaderSourceManager::~EntityShaderSourceManager() = default;

std::optional<std::size_t> LDDrift::EntityShaderSourceManager::FindEntityShaderSource(const std::uint64_t id) const {
    for (std::size_t ShaderSource = 0; ShaderSource < sources.size(); ++ShaderSource) {
        if (sources[ShaderSource].ID == id) {
            return ShaderSource;
        }
    }
    return std::nullopt;
}

void LDDrift::EntityShaderSourceManager::AddShaderSource(const EntityShaderSource& entityShaderSource) {
    if (FindEntityShaderSource(entityShaderSource.ID) == std::nullopt) {
        sources.push_back(entityShaderSource);
    }
}

void LDDrift::EntityShaderSourceManager::RemoveShaderSource(const std::uint64_t id) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        sources.erase(sources.begin() + static_cast<DeferenceType>(FoundResult.value()));
    }
}

bool LDDrift::EntityShaderSourceManager::IsNullShaderSource(const EntityShaderSource& source) {
    if ((source.FragmentShaderSource == std::nullopt && source.FragmentShaderSourceLocation == std::nullopt) &&
        (source.VertexShaderSource == std::nullopt && source.VertexShaderSourceLocation == std::nullopt)) {
        return true;
    }
    return false;
}

void LDDrift::EntityShaderSourceManager::RemoveShaderSource(const std::uint64_t id,
                                                            const ShaderSourceType& type) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        if (type == LDDrift::ShaderSourceType::VertexShader) {
            sources[FoundResult.value()].VertexShaderSource = std::nullopt;
            sources[FoundResult.value()].VertexShaderSourceLocation = std::nullopt;
        } else if (type == LDDrift::ShaderSourceType::FragmentShader) {
            sources[FoundResult.value()].FragmentShaderSource = std::nullopt;
            sources[FoundResult.value()].FragmentShaderSourceLocation = std::nullopt;
        }

        if (IsNullShaderSource(sources[FoundResult.value()])) {
            sources.erase(sources.begin() + static_cast<DeferenceType>(FoundResult.value()));
        }
    }
}

void LDDrift::EntityShaderSourceManager::Reset() {
    sources.clear();
}

std::optional<std::string> LDDrift::EntityShaderSourceManager::GetShaderSource(
    const std::uint64_t id, const ShaderSourceType& type) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        if (type == LDDrift::ShaderSourceType::VertexShader) {
            return sources[FoundResult.value()].VertexShaderSource;
        } else if (type == LDDrift::ShaderSourceType::FragmentShader) {
            return sources[FoundResult.value()].FragmentShaderSource;
        }
    }
    return std::nullopt;
}

bool LDDrift::EntityShaderSourceManager::IsUseVertexShader(const std::uint64_t id) const {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        return sources[FoundResult.value()].VertexShaderSource != std::nullopt;
    }
    return false;
}

bool LDDrift::EntityShaderSourceManager::IsUseFragmentShader(const std::uint64_t id) const {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        return sources[FoundResult.value()].FragmentShaderSource != std::nullopt;
    }
    return false;
}

std::optional<std::filesystem::path> LDDrift::EntityShaderSourceManager::GetShaderSourceLocation(
    const std::uint64_t id, const ShaderSourceType& ShaderType) const {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        if (ShaderType == LDDrift::ShaderSourceType::VertexShader) {
            return sources[FoundResult.value()].VertexShaderSourceLocation;
        } else if (ShaderType == LDDrift::ShaderSourceType::FragmentShader) {
            return sources[FoundResult.value()].FragmentShaderSourceLocation;
        }
    }
    return std::nullopt;
}
