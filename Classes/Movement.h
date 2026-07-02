#pragma once
#include "cocos2d.h"
#include "GamepadInputComponent.h";

class Movement : public cocos2d::Node
{
public:
	CREATE_FUNC(Movement);

	void Init();
	void update(float delta) override;
    cocos2d::Sprite* _Spaceship = nullptr;

private:
    float delta = 1.0f;
    cocos2d::EventListenerKeyboard* _keyboardListener = nullptr;
    bool _wHeld = false;
    bool _aHeld = false;
    bool _sHeld = false;
    bool _dHeld = false;
    float speed = 8000.0f;
    bool _keyboardShooting = false;
    cocos2d::Size _visibleSize;
    cocos2d::Vec2 _origin;
    static const int scale = 5;
    cocos2d::Vec2 _playerPosition;
    float _shootcooldown = 0.2f;
    float _cooldowntime = 0.0f;
    cocos2d::Vec2 _velocity = cocos2d::Vec2(0.0f, 0.0f);
    float _maxvel = 2000.0f;

    GamepadInputComponent* _inputComponent = nullptr;
};
