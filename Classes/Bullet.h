#pragma once
#include "cocos2d.h"

class Bullet : public cocos2d::Node
{	
public:
	CREATE_FUNC(Bullet);

	void Init(float scale);

	void update(float delta) override;
private:
	cocos2d::Sprite* _bulletT;
	cocos2d::Sprite* _bulletB;
};

