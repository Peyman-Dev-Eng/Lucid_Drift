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
#ifndef LUCID_DRIFT_EXCEPT_H
#define LUCID_DRIFT_EXCEPT_H
#include <string>
#define NULL_STRING "NULL_VALUE"
#define OVERFLOW_ERROR_TITLE "Overflow error"
#define RUNTIME_ERROR_TITLE "Runtime error"
#define LOGIC_ERROR_TITLE "Logic error"

namespace LDDrift
{
    class Except final : private std::exception
    {
    public: // constructors and destructor
        // default constructors : start
        Except();
        Except(const Except&);
        Except& operator=(const Except&);
        Except& operator=(Except&&) noexcept;
        Except(Except&&) noexcept;
        // default constructors : end

        // main constructors : start
        Except(const std::string& _program, const std::string& _message);
        Except(const std::string& _program, const std::string& _throwErrorFromLocation, const std::string& _message);
        // main constructors : end
        ~Except() override;

    public:
        std::string program;
        std::string message;
        std::string ErrorFromLocation;
    };
}
#endif
