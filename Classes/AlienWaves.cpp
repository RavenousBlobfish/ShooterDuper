#include "AlienWaves.h"
#include "Alien.h"
#include <cmath>

USING_NS_CC;

void AlienWaves::Init()
{
	_time = 0.0f;
	_cooldownTime = 0.0f;
	_cooldown = 0.0f;
	_waveFrequency = 100;
	_waveAmplitude = 100;
	_speed = 250;
	_spawnHeight = 0.0f;
	_shootFrequency = 1.5f;
	_bulletspeed = 250 + _speed;

	this->scheduleUpdate();
}

void AlienWaves::update(float delta)
{
	_time += delta;
	_cooldownTime += delta;

	if (_cooldownTime >= _cooldown)
	{
		auto alien = Alien::create();
		alien->Init(_waveFrequency, _waveAmplitude, _speed, _spawnHeight, _shootFrequency, _bulletspeed);
		this->addChild(alien, 0);
		_cooldownTime = 0.0f;

		_cooldown = cocos2d::random(2, 4) / (_time / 25.0f + 1);

		_waveFrequency = cocos2d::random(250, 800);
		_waveAmplitude = cocos2d::random(0, 800);
		_speed = cocos2d::random(300, 500) * (_time / 60.0f + 1);
		_spawnHeight = cocos2d::random(-0.4, 0.4);
		_shootFrequency = cocos2d::random(1.0f, 2.0f) / (_time / 60.0f + 1);
		_bulletspeed = cocos2d::random(300, 600) * (_time / 60.0f + 1) + _speed;
	}
}
