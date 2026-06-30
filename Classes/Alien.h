#pragma once
#include "cocos2d.h"

class Alien : public cocos2d::Node
{
public:
	void Init(float frequency, float amplitude, float speed, float y, float shoot, float bulletspeed);
	void update(float delta) override;
	CREATE_FUNC(Alien);
private:
	float _speed;
	float _amplitude;
	float _frequency;
	cocos2d::Vec2 _startpos;
	float _time;
	float _shoot;
	float _bulletspeed;
	cocos2d::Sprite* _alien;
	cocos2d::Vec2 _Apos;
	cocos2d::Vec2 _Bpos;
};

