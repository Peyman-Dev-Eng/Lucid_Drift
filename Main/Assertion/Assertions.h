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

#ifndef LUCID_DRIFT_ASSERTIONS_H
#define LUCID_DRIFT_ASSERTIONS_H
#include <iostream>
#include <string>
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define RESET "\033[0m"

namespace LDDrift::Assertions
{
    [[noreturn]] void PrintLog(const char* condition, const char* file, int line, const char* function, const char* message);
}

// global assert
#define GLB_assert(cond) \
    cond ? (void)0 : LDDrift::Assertions::PrintLog(#cond, __FILE__, __LINE__, __func__, nullptr);

// can`t open file assert
#define COF_assert(cond) \
    cond.is_open() ? (void)0 : LDDrift::Assertions::PrintLog(#cond, __FILE__, __LINE__, __func__, "can not open file");

// not available os assert
#define NAO_assert(cond) \
    cond ? (void)0 : LDDrift::Assertions::PrintLog(#cond, __FILE__, __LINE__, __func__, "our engine does not support your operating system.");

// out of range assert
#define OOR_assert(value, min, max) \
    (((min) <= (value)) && ((value) <= (max))) ? (void)0 : LDDrift::Assertions::PrintLog(#min "<=" #value "<=" #max, __FILE__, __LINE__, __func__, "value is out of range");

// custom message assert
#define CTM_assert(cond, msg) \
    cond ? (void)0 : LDDrift::Assertions::PrintLog(#cond, __FILE__, __LINE__, __func__, msg);

// null pointer value assert
#define NPV_assert(pointer) \
    pointer != nullptr ? (void)0 : LDDrift::Assertions::PrintLog(#pointer, __FILE__, __LINE__, __func__, "pointer is null" );

#endif
