#pragma once

#include <string>
#include <vector>
#include <iostream>

#include "scriptPatterns.h"

enum class ScriptState {
	First,
	Second,
	Offline
};

class ScriptManager {
public:

	ScriptManager();
	~ScriptManager();

	static void StartScript(ScriptState state);
	static void setPickPattern(ScriptState state);

	static bool Pick(const std::string& character);
	static bool EnemyPick(const std::string& character);

	static TypeOfPick getCurrentActionType();
	static bool isDraftComplete();
	static bool isOurPick() { return pick_action; }
	static int getPickQueue() { return current_pick_queue; }

	static void IncreasePickQueue();
	static void IncreaseEnemyQueue(TypeOfPick type);

	static int getCurrentPlayerUIQueue(TypeOfPick type);
	static int getCurrentEnemyUIQueue(TypeOfPick type);

private:

	static bool pick_action;

	static int player_ban_ui_queue;
	static int enemy_ban_ui_queue;
	static int player_pick_ui_queue;
	static int enemy_pick_ui_queue;

	static int current_pick_queue;
	static std::vector<std::pair<bool, TypeOfPick>> current_pick_pattern;
};