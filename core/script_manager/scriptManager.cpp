#include "scriptManager.hpp"

#include <thread>

#include "wx/wx.h"

#include "../data_manager/dataManager.hpp"
#include "../../gui/panels_id.h"
#include "../../gui/methods_id.h"

#include "../../web/draft_cummunicator/draftCommunicator.hpp"

#include "../../gui/handler/ui_refresh.hpp"

bool ScriptManager::pick_action = false;
int ScriptManager::player_ban_ui_queue = 0;
int ScriptManager::enemy_ban_ui_queue = 0;
int ScriptManager::player_pick_ui_queue = 0;
int ScriptManager::enemy_pick_ui_queue = 0;
int ScriptManager::current_pick_queue = 0;
std::vector<std::pair<bool, TypeOfPick>> ScriptManager::current_pick_pattern = {};

void ScriptManager::StartScript(ScriptState state)
{
	pick_action = (state == ScriptState::First);
	setPickPattern(state);
	current_pick_queue = 0;
    player_ban_ui_queue = 0;
    enemy_ban_ui_queue = 0;
    player_pick_ui_queue = 0;
    enemy_pick_ui_queue = 0;
}

void ScriptManager::setPickPattern(ScriptState state) {
	if (state == ScriptState::First) {
		current_pick_pattern = script_pattern::first_pick_pattern;
	}
	else if (state == ScriptState::Second) {
		current_pick_pattern = script_pattern::second_pick_pattern;
	}
	else {
		std::cerr << "Invalid state for setting pick pattern.\n";
	}
}

bool ScriptManager::Pick(const std::string& character) {

    if (isDraftComplete()) {
        std::cerr << "Draft is already complete.\n";
        return false;
    }

    if (!pick_action || current_pick_queue >= current_pick_pattern.size() || !current_pick_pattern[current_pick_queue].first) {
        std::cerr << "It's not our turn to pick or ban.\n";
        return false;
    }

    if (!DraftDataManager::isCharacterAvailable(character)) {
        std::cerr << "Character " << character << " is not available for picking or banning.\n";
        return false;
    }

    const auto& action = current_pick_pattern[current_pick_queue];
    if (action.second == TypeOfPick::Pick) {
        std::cout << "We picked: " << character << "\n";
        DraftDataManager::setPlayerPick(1, character);
        player_pick_ui_queue++;
    }
    else {
        std::cout << "We banned: " << character << "\n";
        DraftDataManager::setPlayerBan(1, character);
        player_ban_ui_queue++;
    }
    std::string char_name = character;

#ifndef DEBUG_MY_OWN

    std::thread([char_name, action]() {

        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        if (!DraftCommunicator::SendPick(char_name, action.second)) {
            // do some shit staff
        }

    }).detach();

#endif

    return true;
}

bool ScriptManager::EnemyPick(const std::string& character) {
    if (isDraftComplete()) {
        std::cerr << "Draft is already complete.\n";
        return false;
    }

    std::cout << "current_pick_queue" << current_pick_queue << std::endl;
    if (pick_action || current_pick_queue >= current_pick_pattern.size() || current_pick_pattern[current_pick_queue].first) {
        std::cerr << "It's not opponent's turn to pick or ban.\n";
        return false;
    }

    if (!DraftDataManager::isCharacterAvailable(character)) {
        std::cerr << "Character " << character << " is not available for picking or banning.\n";
        return false;
    }

    const auto& action = current_pick_pattern[current_pick_queue];
    if (action.second == TypeOfPick::Pick) {
        std::cout << "Opponent picked: " << character << "\n";
        DraftDataManager::setPlayerPick(2, character);
    }
    else {
        std::cout << "Opponent banned: " << character << "\n";
        DraftDataManager::setPlayerBan(2, character);
    }

    RefreshUI::RefreshPanel(al_id_panel::MAIN_PANEL, al_id::MAIN_PANEL_ENEMY_PICK_ACCEPT);

    return true;
}

TypeOfPick ScriptManager::getCurrentActionType() {
    if (current_pick_queue >= current_pick_pattern.size()) {
        throw std::runtime_error("Draft is complete. No current action available.");
    }
    return current_pick_pattern[current_pick_queue].second;
}

// Проверить, завершен ли драфт
bool ScriptManager::isDraftComplete() {
    return current_pick_queue >= current_pick_pattern.size();
}

void ScriptManager::IncreasePickQueue()
{
    current_pick_queue++;
    if (current_pick_queue < current_pick_pattern.size()) {
        pick_action = current_pick_pattern[current_pick_queue].first;
    }
    else {
        std::cout << "Draft completed.\n";
    }
}

void ScriptManager::IncreaseEnemyQueue(TypeOfPick type)
{
    if (type == TypeOfPick::Ban)
    {
        enemy_ban_ui_queue++;
    }
    else
    {
        enemy_pick_ui_queue++;
    }
}

// Возвращаем текущий индекс для UI
int ScriptManager::getCurrentPlayerUIQueue(TypeOfPick type) {
    return (type == TypeOfPick::Ban) ? player_ban_ui_queue : player_pick_ui_queue;
}

int ScriptManager::getCurrentEnemyUIQueue(TypeOfPick type) {
    return (type == TypeOfPick::Ban) ? enemy_ban_ui_queue : enemy_pick_ui_queue;
}
