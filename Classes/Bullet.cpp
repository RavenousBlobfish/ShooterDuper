#include "Bullet.h"
#include "Collision.h"

USING_NS_CC;
void Bullet::Init(float scale)
{
    _bulletT = Sprite::create("Bullet.png");
    _bulletB = Sprite::create("Bullet.png");

    Collision::getInstance()->Bullet(_bulletT, true);
    Collision::getInstance()->Bullet(_bulletB, true);

    _bulletT->setPosition(cocos2d::Vec2(17.75, 14.05) * scale);
    _bulletT->setScale(scale);

    this->addChild(_bulletT, 0);

    _bulletB->setPosition(cocos2d::Vec2(17.75, -14.05) * scale);
    _bulletB->setScaleX(scale);
    _bulletB->setScaleY(-scale);

    this->addChild(_bulletB, 0);

    _bulletT->getTexture()->setAliasTexParameters();
    _bulletB->getTexture()->setAliasTexParameters();

    scheduleUpdate();
}

void Bullet::update(float delta)
{   
    if (_bulletT != nullptr) _bulletT->setPositionX(_bulletT->getPositionX() + 4000 * delta);
    if (_bulletB != nullptr) _bulletB->setPositionX(_bulletB->getPositionX() + 4000 * delta);
    
	if (_bulletT != nullptr && _bulletT->getPositionX() > Director::getInstance()->getVisibleSize().width + 100)
	{
        Collision::getInstance()->Bullet(_bulletT, false);
		_bulletT->removeFromParentAndCleanup(true);
        _bulletT = nullptr;
	}
    if (_bulletB != nullptr && _bulletB->getPositionX() > Director::getInstance()->getVisibleSize().width + 100)
    {
        Collision::getInstance()->Bullet(_bulletB, false);
        _bulletB->removeFromParentAndCleanup(true);
        _bulletB = nullptr;
    }
}