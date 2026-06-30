#pragma once
#include "cocos2d.h"

class BackGround : public cocos2d::Node
{
public:
	CREATE_FUNC(BackGround);
	void Init(char const *filename, float speed, float offset);
	void update(float delta) override;
private:
	cocos2d::Sprite* _BackGround[2] = { nullptr };
	float _speed;
	cocos2d::Size _visibleSize;
	cocos2d::Vec2 _origin;
	float _length;
	float _offset;
};

