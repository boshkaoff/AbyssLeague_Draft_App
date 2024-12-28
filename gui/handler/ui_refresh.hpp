// ===============================================================
//  AbyssLeague - Proprietary Software
//  Copyright (c) 2024 AbyssLeague Inc. All rights reserved.
// ===============================================================
//
//  This file is part of the AbyssLeague software suite.
//
//  Unauthorized copying, modification, distribution, or use of this file,
//  via any medium, is strictly prohibited without prior written consent
//  from AbyssLeague Inc.
//
//  This software and its source code contain confidential and proprietary
//  information of AbyssLeague Inc. Any disclosure, reproduction,
//  reverse engineering, or use of this file, in whole or in part, without
//  explicit authorization, is a violation of applicable laws and will be
//  prosecuted to the fullest extent.
//
//  For licensing inquiries or additional information, please contact:
//  abyssleague.corp@gmail.com
//
// ===============================================================

#ifndef UI_REFRESHER_HPP
#define UI_REFRESHER_HPP

#include <wx/window.h>
#include "../panels_id.h"
#include "../methods_id.h"

class RefreshUI
{
public:
	static void RefreshPanel(
		int panelId,
		int methodId
	);
};

#endif // !UI_REFRESHER_HPP
