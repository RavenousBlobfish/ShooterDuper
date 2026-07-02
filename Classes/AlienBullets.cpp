#include "AlienBullets.h"
#include "Collision.h"
USING_NS_CC;

void AlienBullets::Init(float bulletspeed, cocos2d::Vec2 Apos)
{
	_bulletspeed = bulletspeed;
	_AlienPos = Apos;
	_origin = Director::getInstance()->getVisibleOrigin();

	_bullet = Sprite::create("AlienBullet.png");

	Collision::getInstance()->AlienBullet(this, true);

	_bullet->setScale(5.0f);
	setPosition(_AlienPos);
	_bullet->getTexture()->setAliasTexParameters();
	this->addChild(_bullet);

	this->scheduleUpdate();
}

void AlienBullets::update(float delta)
{
	_BulletPos = getPosition();
	setPosition(cocos2d::Vec2(_BulletPos.x - _bulletspeed * delta, _BulletPos.y));

	if (_BulletPos.x < _origin.x - 100)
	{
		Collision::getInstance()->AlienBullet(this, false);
		this->removeFromParentAndCleanup(true);
	}
}