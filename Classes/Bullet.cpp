#include "Bullet.h"
#include "Collision.h"

USING_NS_CC;
void Bullet::Init(float scaleX, float scaleY)
{
    _bullet = Sprite::create("Bullet.png");

    Collision::getInstance()->Bullet(this, true);
    this->addChild(_bullet, 0);
    _bullet->setScaleX(scaleX);
    _bullet->setScaleY(scaleY);
    _bullet->getTexture()->setAliasTexParameters();

    scheduleUpdate();
}

void Bullet::update(float delta)
{   
    setPositionX(getPositionX() + 4000 * delta);
    
	if (getPositionX() > Director::getInstance()->getVisibleSize().width + 100)
	{
        Collision::getInstance()->Bullet(this, false);
		removeFromParentAndCleanup(true);
	}
}