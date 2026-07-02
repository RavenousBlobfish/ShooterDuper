#include "Alien.h"
#include "AlienBullets.h"
#include "Collision.h"

USING_NS_CC;

void Alien::Init(float frequency, float amplitude, float speed, float y, float shoot, float bulletspeed)
{
	_time = 0.0f;
	_amplitude = amplitude;
	_frequency = frequency;
	_speed = speed;
	_shootfrequency = shoot;
	_bulletspeed = bulletspeed;
	auto visibleSize = Director::getInstance()->getVisibleSize();
	auto origin = Director::getInstance()->getVisibleOrigin();
	_alien = Sprite::create("Alien.png");

	Collision::getInstance()->Alien(this, true);

	_alien->setScale(5.0f); 
	this->addChild(_alien);
	_alien->getTexture()->setAliasTexParameters();
	_startpos = cocos2d::Vec2(origin.x + visibleSize.width + 100.0f, origin.y + visibleSize.height / 2 + y * visibleSize.height);
	setPosition(_startpos);

	this->scheduleUpdate();
}

void Alien::update(float delta)
{
	_time += delta;
	_AlienPos = getPosition();
	setPosition(_AlienPos.x - _speed * delta, _startpos.y + _amplitude * std::cos((_AlienPos.x - _startpos.x) / _frequency));

	if (_time >= _shootfrequency)
	{
		auto bullet = AlienBullets::create();
		bullet->Init(_bulletspeed, _AlienPos);
		this->getParent()->addChild(bullet, 0);
		_time = 0.0f;
	}

	if (_AlienPos.x < Director::getInstance()->getVisibleOrigin().x - 100.0f)
	{
		Collision::getInstance()->Alien(this, false);
		this->unscheduleUpdate();
		removeFromParentAndCleanup(true);
	}
}