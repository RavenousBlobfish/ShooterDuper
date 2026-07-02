#pragma once

#include "InputComponent.h"

class GamepadInputComponent : public InputComponent
{
public:
	void Init();

	virtual float GetInputX() const override { return m_X + m_X_d + m_X_d; }
	virtual float GetInputY() const override { return m_Y + m_Y_w + m_Y_s; }
	virtual bool GetInputFire() const override { return m_FirePressed; }

	CREATE_FUNC(GamepadInputComponent);

	void onKeyboardDown(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);
	void onKeyboardUp(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);

	void onConnectController(cocos2d::Controller* controller, cocos2d::Event* event);
	void onDisconnectedController(cocos2d::Controller* controller, cocos2d::Event* event);
	void onKeyDown(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event);
	void onKeyUp(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event);
	void onAxisEvent(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event);

	std::string deviceName;

private:
	float m_X_a = 0.0f;
	float m_X_d = 0.0f;
	float m_Y_w = 0.0f;
	float m_Y_s = 0.0f;
	float m_X = 0.0f;
	float m_Y = 0.0f;
	bool m_FirePressed = false;
};

