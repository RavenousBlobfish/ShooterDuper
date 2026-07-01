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
	cocos2d::Sprite* _background;
	cocos2d::Menu* _menu;
	int _menuID;
	int _prevID;
};

