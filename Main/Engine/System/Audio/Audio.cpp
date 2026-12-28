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

#include "Audio.h"
#include "System/Core/Core.h"
#include <fstream>
#include <sstream>
#include <iterator>
LDDrift::Audio::Audio() = default;

LDDrift::Audio::~Audio() = default;

void LDDrift::Audio::Initialize() {
    AudioID = CORE_PTR->idGenerator.GenerateID();
}

void LDDrift::Audio::Destroy() const {
    CORE_PTR->idGenerator.DeactivateID(AudioID);
}

void LDDrift::Audio::ReadWavFile(const std::filesystem::path& wavFilePath) {
    std::ifstream INPUTFILE_wavAudioData(wavFilePath, std::ios::binary);
    if (!INPUTFILE_wavAudioData.is_open()) {
        throw LDDrift::Except(ENGINE_PROGRAM, AUDIO_ASSET,
                              std::string(RUNTIME_ERROR_TITLE) + ": could not to open " + wavFilePath.string());
    }
    INPUTFILE_wavAudioData.seekg(0);
    std::string FileStringData{
        std::istreambuf_iterator<char>(INPUTFILE_wavAudioData), std::istreambuf_iterator<char>()
    };


}
