#pragma once
#include "cocos2d.h"
#include "Stats.h"

class Collision : public cocos2d::Node
{
public:
	CREATE_FUNC(Collision);
	void Init();

	void Bullet(cocos2d::Node* bullet, bool add);
	void Player(cocos2d::Node* player, bool add);
	void AlienBullet(cocos2d::Node* alienbullet, bool add);
	void Alien(cocos2d::Node* alien, bool add);

	void update(float delta) override;
	static Collision* getInstance();
	static void DestroyInstance();
private:
	std::vector<cocos2d::Node*> _Bullets;
	std::vector<cocos2d::Node*> _AlienBullets;
	std::vector<cocos2d::Node*> _Aliens;
	cocos2d::Node* _Player;
	Stats* _stats;
	static Collision* _instance;

	cocos2d::Vec2 _PlayerHitbox = cocos2d::Vec2(216, 234);
	cocos2d::Vec2 _AlienHitbox = cocos2d::Vec2(288, 288);

	cocos2d::Vec2 _EnemyPosition = cocos2d::Vec2(0, 0);


};

