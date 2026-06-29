#pragma once
#include "cocos2d.h"

class Movement : public cocos2d::Node
{
public:
	CREATE_FUNC(Movement);

	void Init();
	void update(float delta) override;

private:
    cocos2d::Sprite* _Spaceship = nullptr;
    float delta = 1.0f;
    cocos2d::EventListenerKeyboard* _keyboardListener = nullptr;
    bool _wHeld = false;
    bool _aHeld = false;
    bool _sHeld = false;
    bool _dHeld = false;
    float speed = 200.0f;
    float bulletspeed = 10000.0f;
    bool _shooting = false;
    cocos2d::Size _visibleSize;
    cocos2d::Vec2 _origin;
    static const int scale = 5;
    cocos2d::Vec2 _pPos;
    float cooldown = 0.1f;
    float time = 0.0f;
    cocos2d::Vec2 _velocity = cocos2d::Vec2(0.0f, 0.0f);
    float _maxvel = 2500.0f;
};
