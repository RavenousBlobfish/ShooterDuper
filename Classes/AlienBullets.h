#pragma once
#include "cocos2d.h"

class AlienBullets : public cocos2d::Node
{
public:
	void Init(float bulletspeed, cocos2d::Vec2 Apos);
	void update(float delta) override;
	CREATE_FUNC(AlienBullets);
private:
	float _bulletspeed;
	cocos2d::Vec2 _AlienPos;
	cocos2d::Vec2 _BulletPos;
	cocos2d::Sprite* _bullet;
	cocos2d::Vec2 _origin;
};

