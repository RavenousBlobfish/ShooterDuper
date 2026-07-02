#pragma once

#include "cocos2d.h"

class InputComponent : public cocos2d::Node
{
public:
	virtual float GetInputX() const = 0;
	virtual float GetInputY() const = 0;
	virtual bool GetInputFire() const = 0;
};