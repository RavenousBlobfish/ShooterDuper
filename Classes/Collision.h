#pragma once
#include "cocos2d.h"

class Collision : public cocos2d::Node
{
public:
	CREATE_FUNC(Collision);
	void Init();

	void Bullet(cocos2d::Sprite* bullet, bool add);
	void Player(cocos2d::Sprite* player, bool add);
	void AlienBullet(cocos2d::Sprite* alienbullet, bool add);
	void Alien(cocos2d::Sprite* alien, bool add);

	void update(float delta) override;
	static Collision* getInstance();
private:
	std::vector<cocos2d::Sprite*> _Bullets;
	std::vector<cocos2d::Sprite*> _AlienBullets;
	std::vector<cocos2d::Sprite*> _Aliens;
	cocos2d::Sprite* _Player;
	static Collision* _instance;

	cocos2d::Vec2 _Pbox = cocos2d::Vec2(216, 234);
	cocos2d::Vec2 _Abox = cocos2d::Vec2(209, 209);

	float _box[4];
	cocos2d::Vec2 _pos;
	cocos2d::Vec2 _Epos = cocos2d::Vec2(0, 0);

};

