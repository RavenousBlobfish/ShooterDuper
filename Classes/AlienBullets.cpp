#include "AlienBullets.h"
#include "Collision.h"
USING_NS_CC;

void AlienBullets::Init(float bulletspeed, cocos2d::Vec2 Apos)
{
	_bulletspeed = bulletspeed;
	_Apos = Apos;
	_origin = Director::getInstance()->getVisibleOrigin();

	_bullet = Sprite::create("AlienBullet.png");

	Collision::getInstance()->AlienBullet(_bullet, true);

	_bullet->setScale(5.0f);
	_bullet->setPosition(_Apos);
	_bullet->getTexture()->setAliasTexParameters();
	this->addChild(_bullet);

	this->scheduleUpdate();
}

void AlienBullets::update(float delta)
{
	_Bpos = _bullet->getPosition();
	_bullet->setPosition(cocos2d::Vec2(_Bpos.x - _bulletspeed * delta, _Bpos.y));

	if (_Bpos.x < _origin.x - 100)
	{
		Collision::getInstance()->AlienBullet(_bullet, false);
		this->removeFromParentAndCleanup(true);
	}
}