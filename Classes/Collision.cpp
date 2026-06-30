#include "Collision.h"
#include "cocos2d.h"
USING_NS_CC;

Collision* Collision::_instance = nullptr;

void Collision::Player(cocos2d::Node* player, bool add)
{
	if (add) _Player = player;
}
void Collision::Bullet(cocos2d::Node* bullet, bool add)
{
	if (add) _Bullets.push_back(bullet);
	else _Bullets.erase(std::remove(_Bullets.begin(), _Bullets.end(), bullet), _Bullets.end());
}
void Collision::Alien(cocos2d::Node* alien, bool add)
{
	if (add) _Aliens.push_back(alien);
	else _Aliens.erase(std::remove(_Aliens.begin(), _Aliens.end(), alien), _Aliens.end());
}
void Collision::AlienBullet(cocos2d::Node* alienbullet, bool add)
{
	if (add) _AlienBullets.push_back(alienbullet);
	else _AlienBullets.erase(std::remove(_AlienBullets.begin(), _AlienBullets.end(), alienbullet), _AlienBullets.end());
}

void Collision::update(float delta)
{
	cocos2d::Vec2 _pos = _Player->getPosition();
	
	float _box[4];
	_box[0] = _pos.x - _Pbox.x / 2;
	_box[1] = _pos.x + _Pbox.x / 2;
	_box[2] = _pos.y - _Pbox.y / 2;
	_box[3] = _pos.y + _Pbox.y / 2;
	

	std::vector<cocos2d::Node*> bullets = _Bullets;
	std::vector<cocos2d::Node*> alienBullets = _AlienBullets;
	std::vector<cocos2d::Node*> aliens = _Aliens;

	for (size_t i = 0; i < alienBullets.size(); i++)
	{
		_Epos = alienBullets[i]->getPosition();
		if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
		{
			Collision::getInstance()->AlienBullet(alienBullets[i], false);
			alienBullets[i]->removeFromParentAndCleanup(true);
		}
	}

	for (size_t i = 0; i < aliens.size(); i++)
	{
		_Epos = aliens[i]->getPosition();
		if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
		{
			Collision::getInstance()->Alien(aliens[i], false);
			aliens[i]->removeFromParentAndCleanup(true);
		}
	}

	aliens = _Aliens;
	for (size_t a = 0; a < aliens.size(); a++)
	{
		_pos = aliens[a]->getPosition();

		_box[0] = _pos.x - _Abox.x / 2;
		_box[1] = _pos.x + _Abox.x / 2;
		_box[2] = _pos.y - _Abox.y / 2;
		_box[3] = _pos.y + _Abox.y / 2;

		bullets = _Bullets;
		for (size_t i = 0; i < bullets.size(); i++)
		{
			bool alienIsDead = false;
			_Epos = bullets[i]->getPosition();
			if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
			{
				alienIsDead = true;

				Collision::getInstance()->Bullet(bullets[i], false);
				bullets[i]->removeFromParentAndCleanup(true);;
			}
			if (alienIsDead)
			{
				Collision::getInstance()->Alien(aliens[a], false);
				aliens[a]->removeFromParentAndCleanup(true);

			}
		}
	}
}

Collision* Collision::getInstance()
{
	if (_instance == nullptr)
	{
		_instance = Collision::create();
		_instance->retain();
		_instance->scheduleUpdate();
	}
	return _instance;
}

