#ifndef GAME_MANAGER_H_
#define GAME_MANAGER_H_

#include "save.h"

class GameManager {
public:
	void Run();

private:
	void StartNewGame();
	void ContinueLastGame();
	void ShowLoadMenu();
	void Play(const SaveInfo& save);
};

#endif