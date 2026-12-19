/*******************************************************************************
/*                 O P E N  S O U R C E  --  V I N I F E R A                  **
/*******************************************************************************
 *  @brief  Contains the hooks for the extended TActionClass.
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 *  Copyright (c) 2020-2026 Vinifera contributors
 ******************************************************************************/

#pragma once


void TActionClassExtension_Hooks();


/**
 *  Do_Reinforcements has no placement flag. Keep the override local to the
 *  calling action and restore it if another trigger fires during placement.
 */
class ReinforcementPlacementScope final
{
public:
    explicit ReinforcementPlacementScope(bool outside) : Previous(OutsideLocalSize)
    {
        OutsideLocalSize = outside;
    }

    ~ReinforcementPlacementScope() { OutsideLocalSize = Previous; }

    ReinforcementPlacementScope(const ReinforcementPlacementScope&) = delete;
    ReinforcementPlacementScope& operator=(const ReinforcementPlacementScope&) = delete;

    static bool Is_Outside_Local_Size() { return OutsideLocalSize; }

private:
    inline static thread_local bool OutsideLocalSize = false;
    const bool Previous;
};
