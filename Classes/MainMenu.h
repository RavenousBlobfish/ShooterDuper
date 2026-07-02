#pragma once
#include "cocos2d.h"

class MainMenu : public cocos2d::Node
{
public:
	CREATE_FUNC(MainMenu);
	void Init();
	void menuCloseCallback(Ref* pSender);
	void StartGame(Ref* pSender);
private:
	cocos2d::Menu* _menu = nullptr;
	int _menuMusicID;
	int _previousMusicID;
	cocos2d::Sprite* _title = nullptr;
};

