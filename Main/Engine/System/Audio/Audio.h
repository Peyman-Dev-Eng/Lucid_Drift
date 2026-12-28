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

#ifndef LUCID_DRIFT_AUDIO_H
#define LUCID_DRIFT_AUDIO_H
#include <thread>
#include <type_traits>
#include <cstdint>
#include <filesystem>
#include <stdfloat>
#include <vector>

namespace LDDrift
{
    struct AudioData_WAV
    {
        std::float32_t Second;
        std::uint64_t SampleRate;
        std::uint8_t Channels;
        std::uint64_t StartByte;
        std::uint8_t BlockAlign;
        std::uint64_t ByteRate;
        std::uint8_t BitsPerSample;
        std::uint64_t AudioDataSize;
        std::pmr::vector<std::int16_t> data;
    };

    class Audio final
    {
    private:
        AudioData_WAV wav;
        std::uint64_t AudioID;
    private:
        std::string AudioExctractorFunction_DataSection(const std::string& data);

    public:
        Audio();
        ~Audio();
        void Initialize();
        void Destroy() const;
        void ReadWavFile(const std::filesystem::path& wavFilePath);
    };

    class AudioManager final
    {
        std::pmr::vector<Audio> audios;

    public:
        AudioManager();
        ~AudioManager();
    };
} // LDDrift

#endif // LUCID_DRIFT_AUDIO_H
