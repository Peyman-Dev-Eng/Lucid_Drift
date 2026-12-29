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
#include <array>
#define INIT_VOLUME_VALUE (1.0)
#define WAV_FORMAT_FILE "RIFF"
#define DATA_CHUNCK_ID "data"
#define FORMAT_CHUNCK_ID "fmt "
#define AUDIO_FILE_TYPE "WAVE"
#define CHUNK_ID_BYTESIZE (4)
#define CHUNK_DATA_SIZE_BYTESIZE (4)
#define FILE_STRUCT_BYTEOFFSET (0)
#define FILE_STRUCT_BYTESIZE (4)
#define FILE_SIZE_BYTEOFFSET (4)
#define FILE_SIZE_BYTESIZE (4) /* data file size */
#define FILE_FORMAT_BYTEOFFSET (8)
#define FILE_FORMAT_BYTESIZE (4)
#define FILE_START_DATA_BYTEOFFSET (12)
#define INT32_SIZE (sizeof(std::int32_t))

using foffset_t = unsigned long int; // file data offset
using fsize_t = unsigned long int; // file data size
using fformat_t = char*;
using fstruct_t = char*;
using fpath_t = std::filesystem::path;

namespace LDDrift
{
    struct Chunk
    {
        std::string _chunck_id;
        foffset_t _main_offset;
        fsize_t _main_size;
        foffset_t _data_offset;
        fsize_t _data_size;
    };

    struct AudioData_WAV
    {
        std::float32_t Second{};
        std::uint32_t SampleRate{};
        std::uint64_t FrameCount{};
        std::uint8_t Channels{};
        std::uint64_t StartByte{};
        std::uint16_t BlockAlign{};
        std::uint32_t ByteRate{};
        std::uint8_t BitsPerSample{};
        std::uint64_t AudioDataSize{};
        std::pmr::vector<std::int32_t> Samples{};
        std::pmr::vector<Chunk> Chunks{};
        fsize_t FileSize{};
        fformat_t FileFormat{};
        fstruct_t FileStruct{};
        fpath_t FilePath{};
    };

    using AudioWavData_t = std::int32_t;
    using AudioWavDataSize_t = std::int32_t;
    using AudioWavHexdecimal_t = std::int32_t;
    using AudioWavDecimal_t = std::int32_t;

    class Audio final
    {
    private:
        AudioData_WAV wav;
        std::uint64_t AudioID;
        std::float32_t Volume = INIT_VOLUME_VALUE;

    private:
        [[nodiscard]] std::optional<Chunk> GetDataChunk() const;


    public:
        Audio();
        ~Audio();
        void Initialize();
        void Destroy() const;
        void ReadWavFile(const std::filesystem::path& wavFilePath);
        void LoadAudio();
        void SetVolume(std::float16_t targetVolume);
        [[nodiscard]] std::uint64_t GetAudioID() const;
    };

    class AudioManager final
    {
        std::pmr::vector<Audio> audios;

    public:
        AudioManager();
        ~AudioManager();
    };

    class AudioMixer final
    {
    public:
        AudioMixer();
        ~AudioMixer();
    };

    class AudioBackend final
    {
    public:
        AudioBackend();
        ~AudioBackend();
    };
} // LDDrift

#endif // LUCID_DRIFT_AUDIO_H
