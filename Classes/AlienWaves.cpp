#include "AlienWaves.h"
#include "Alien.h"
#include <cmath>

USING_NS_CC;

void AlienWaves::Init()
{
	_time = 0.0f;
	_Ctime = 0.0f;
	_cooldown = 0.0f;
	_frequency = 100;
	_amplitude = 100;
	_speed = 250;
	_y = 0.0f;
	_shoot = 1.5f;
	_bulletspeed = 250 + _speed;

	this->scheduleUpdate();
}

void AlienWaves::update(float delta)
{
	_time += delta;
	_Ctime += delta;
	_mult = std::pow(2, _time / 40.0f);

	if (_Ctime >= _cooldown)
	{
		auto alien = Alien::create();
		alien->Init(_frequency, _amplitude, _speed, _y, _shoot, _bulletspeed);
		this->addChild(alien, 0);
		_Ctime = 0.0f;

		_cooldown = cocos2d::random(2, 4) / (_time / 10.0f + 1);

		_frequency = cocos2d::random(250, 800);
		_amplitude = cocos2d::random(0, 800);
		_speed = cocos2d::random(300, 800) * std::pow(1.2f, _time / 40.0f);
		_y = cocos2d::random(-0.4, 0.4);
		_shoot = cocos2d::random(0.5f, 2.0f) / (_time / 20.0f + 1);
		_bulletspeed = cocos2d::random(300, 800) * _mult + _speed;
	}
}
