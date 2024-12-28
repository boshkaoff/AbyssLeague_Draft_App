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

#ifndef END_POINTS_H
#define END_POINTS_H

// Base API URL 
#define API_BASE "/api/v1"

// Account-related endpoints
#define ENDPOINT_REGISTER API_BASE "/account/register"
#define ENDPOINT_LOGIN API_BASE "/account/login"
#define ENDPOINT_UPLOAD_AVATAR API_BASE "/account/avatar/upload"
#define ENDPOINT_GET_AVATAR API_BASE "/account/avatar/"
#define ENDPOINT_LINK_HOYOLAB API_BASE "/account/hoyolab/link"

// Search-related endpoints
#define ENDPOINT_SEARCH_START API_BASE "/search/"
#define ENDPOINT_SEARCH_CANCEL API_BASE "/search/cancel"

// Updater-related endpoints
#define ENDPOINT_CLIENT_VERSION API_BASE "/updater/version?client_type=client"
#define ENDPOINT_DATA_VERSION API_BASE "/updater/version?client_type=data"
#define ENDPOINT_DRAFT_VERSION API_BASE "/updater/version?client_type=draft"
#define ENDPOINT_VERSION API_BASE "/updater/version"
#define ENDPOINT_DOWNLOAD_CLIENT API_BASE "/updater/download?client_type=client"
#define ENDPOINT_DOWNLOAD_DRAFT API_BASE "/updater/download?client_type=draft"
#define ENDPOINT_DOWNLOAD_DATA API_BASE "/updater/download?client_type=data"
#define ENDPOINT_DOWNLOAD API_BASE "/updater/download/"

// Draft-related endpoints
#define ENDPOINT_DRAFT_PING API_BASE "/draft/ping"
#define ENDPOINT_DRAFT_PICK API_BASE "/draft/pick"
#define ENDPOINT_SEND_CHARACTERS API_BASE "/draft/send_characters"

// Match-related endpoints
#define ENDPOINT_SUBMIT_RESULT API_BASE "/match/submit_result"
#define ENDPOINT_MATCH_INFO API_BASE "/match/info"

// Websocket-related endpoints
#define ENDPOINT_WEBSOCKET_CONNECT "/api/websocket/client"

#endif