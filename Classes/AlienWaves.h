#pragma once
#include "cocos2d.h"

class AlienWaves : public cocos2d::Node
{
public:
	void Init();
	void update(float delta) override;
	CREATE_FUNC(AlienWaves);
private:
	float _Ctime;
	float _time;
	float _roc;
	float _mult;


	float _cooldown;
	float _frequency;
	float _amplitude;
	float _speed;
	float _y;
	float _shoot;
	float _bulletspeed;

};

