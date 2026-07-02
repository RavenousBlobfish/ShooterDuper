#pragma once
#include "cocos2d.h"

class AlienWaves : public cocos2d::Node
{
public:
	void Init();
	void update(float delta) override;
	CREATE_FUNC(AlienWaves);
private:
	float _cooldownTime;
	float _time;

	float _cooldown;
	float _waveFrequency;
	float _waveAmplitude;
	float _speed;
	float _spawnHeight;
	float _shootFrequency;
	float _bulletspeed;

};

