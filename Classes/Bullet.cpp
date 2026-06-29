#include "Bullet.h"

USING_NS_CC;
void Bullet::Init(float scale)
{
    auto bulletT = Sprite::create("Bullet.png");
    auto bulletB = Sprite::create("Bullet.png");
    bulletT->setPosition(cocos2d::Vec2(17.75, 14.05) * scale);
    bulletT->setScale(scale);

    this->addChild(bulletT, 0);

    bulletB->setPosition(cocos2d::Vec2(17.75, -14.05) * scale);
    bulletB->setScaleX(scale);
    bulletB->setScaleY(-scale);

    this->addChild(bulletB, 0);

    bulletT->getTexture()->setAliasTexParameters();
    bulletB->getTexture()->setAliasTexParameters();

    scheduleUpdate();
}

void Bullet::update(float delta)
{
	this->setPositionX(this->getPositionX() + 4000 * delta);
	if (this->getPositionX() > Director::getInstance()->getVisibleSize().width + 100)
	{
		this->removeFromParentAndCleanup(true);
	}
}