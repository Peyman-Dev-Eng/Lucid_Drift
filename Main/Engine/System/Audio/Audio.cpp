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
#include <imgui.h>
#include <sstream>
#include <iterator>
#include <typeinfo>

/***********************************************************
 ******************* Start Section *************************
 ***********************************************************
 ***************** Audio Asset Class ***********************
 ***********************************************************/

LDDrift::Audio::Audio() = default;

LDDrift::Audio::~Audio() = default;

void LDDrift::Audio::Initialize() {
    AudioID = CORE_PTR->idGenerator.GenerateID();
}

void LDDrift::Audio::Destroy() const {
    CORE_PTR->idGenerator.DeactivateID(AudioID);
}

std::optional<LDDrift::Chunk> LDDrift::Audio::GetDataChunk() const {
    for (const auto& chunk : wav.Chunks) {
        if (chunk._chunck_id == DATA_CHUNCK_ID) {
            return chunk;
        }
    }
    return std::nullopt;
}

void LDDrift::Audio::ReadWavFile(const std::filesystem::path& wavFilePath) {
    std::ifstream wavFile(wavFilePath, std::ios::binary | std::ios::in);
    if (!wavFile.is_open()) {
        throw LDDrift::Except(ENGINE_PROGRAM, AUDIO_ASSET,
                              std::string(RUNTIME_ERROR_TITLE) + ": can not open " + wavFilePath.string());
    }

    wav.FilePath = wavFilePath;

    // file struct extract data
    wavFile.seekg(FILE_STRUCT_BYTEOFFSET);
    wavFile.read(wav.FileStruct, FILE_STRUCT_BYTESIZE);


    // file size extract data
    wavFile.seekg(FILE_SIZE_BYTEOFFSET);
    wavFile.read(reinterpret_cast<char*>(&wav.FileSize), FILE_SIZE_BYTESIZE);

    // file format extract data
    wavFile.seekg(FILE_FORMAT_BYTEOFFSET);
    wavFile.read(wav.FileFormat, FILE_FORMAT_BYTESIZE);

    foffset_t currentOffset = FILE_START_DATA_BYTEOFFSET;

    while (currentOffset < wav.FileSize) {
        // chunk id extract
        Chunk wavChunk;

        // chunk init
        wavChunk._chunck_id.resize(CHUNK_ID_BYTESIZE, '\0');
        wavChunk._main_offset = 0;
        wavChunk._main_size = 0;
        wavChunk._data_offset = 0;
        wavChunk._data_size = 0;

        wavChunk._main_offset = currentOffset;
        wavFile.seekg(currentOffset);
        wavFile.read(wavChunk._chunck_id.data(), CHUNK_ID_BYTESIZE);

        currentOffset += CHUNK_ID_BYTESIZE;
        wavFile.seekg(currentOffset);
        wavFile.read(reinterpret_cast<char*>(&wavChunk._data_size), CHUNK_DATA_SIZE_BYTESIZE);
        currentOffset += CHUNK_DATA_SIZE_BYTESIZE;

        wavChunk._data_offset = currentOffset;
        wavChunk._main_size = wavChunk._data_size + CHUNK_ID_BYTESIZE + CHUNK_DATA_SIZE_BYTESIZE;

        wav.Chunks.push_back(wavChunk);
    }

    wavFile.close();
}

void LDDrift::Audio::SetVolume(const std::float16_t targetVolume) {
    OOR_assert(targetVolume, 0.0f, 100.0f)
    // translate volume
    Volume = std::floor(targetVolume) / 100;
}

std::uint64_t LDDrift::Audio::GetAudioID() const {
    return AudioID;
}

void LDDrift::Audio::LoadAudio() {}

/***********************************************************
 ******************** End Section **************************
 ***********************************************************
 ***************** Audio Asset Class ***********************
 ***********************************************************/
