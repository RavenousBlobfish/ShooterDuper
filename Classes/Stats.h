#pragma once
#include "cocos2d.h"

class Stats : public cocos2d::Node
{
public:
	CREATE_FUNC(Stats);
	void Init();
	void Hit(float damage);
	void UpdateScore(int score);
	void Reset(Ref* pSender);
	float _health;
	int _score;

private:
	cocos2d::Vec2 _origin;
	cocos2d::Size _visibleSize;
	cocos2d::Vec2 _sPos;
	cocos2d::Vec2 _offset;
	bool _dead = false;
	cocos2d::Sprite* _Health = nullptr;
	cocos2d::Label* _Score = nullptr;

	cocos2d::Sprite* _deathscreen = nullptr;
	cocos2d::MenuItemImage* _ExitButton = nullptr;

};

