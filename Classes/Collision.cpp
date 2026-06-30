#include "Collision.h"
#include "cocos2d.h"
USING_NS_CC;

Collision* Collision::_instance = nullptr;

void Collision::Player(cocos2d::Sprite* player, bool add)
{
	if (add) _Player = player;
}
void Collision::Bullet(cocos2d::Sprite* bullet, bool add)
{
	if (add) _Bullets.push_back(bullet);
	else _Bullets.erase(std::remove(_Bullets.begin(), _Bullets.end(), bullet), _Bullets.end());
}
void Collision::Alien(cocos2d::Sprite* alien, bool add)
{
	if (add) _Aliens.push_back(alien);
	else _Aliens.erase(std::remove(_Aliens.begin(), _Aliens.end(), alien), _Aliens.end());
}
void Collision::AlienBullet(cocos2d::Sprite* alienbullet, bool add)
{
	if (add) _AlienBullets.push_back(alienbullet);
	else _AlienBullets.erase(std::remove(_AlienBullets.begin(), _AlienBullets.end(), alienbullet), _AlienBullets.end());
}

void Collision::update(float delta)
{
	_pos = _Player->getPosition();

	_box[0] = _pos.x - _Pbox.x / 2;
	_box[1] = _pos.x + _Pbox.x / 2;
	_box[2] = _pos.y - _Pbox.y / 2;
	_box[3] = _pos.y + _Pbox.y / 2;

	for (int i = 0; i < _AlienBullets.size(); i++)
	{
		_Epos = _AlienBullets[i]->getPosition();
		if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
		{
			CCLOG("Collision detected!");
		}
	}

	for (int i = 0; i < _Aliens.size(); i++)
	{
		_Epos = _Aliens[i]->getPosition();
		if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
		{
			CCLOG("Collision detected!");
		}
	}

	for (int a = 0; a < _Aliens.size(); a++)
	{
		_pos = _Aliens[a]->getPosition();
		

		_box[0] = _pos.x - _Abox.x / 2;
		_box[1] = _pos.x + _Abox.x / 2;
		_box[2] = _pos.y - _Abox.y / 2;
		_box[3] = _pos.y + _Abox.y / 2;

		for (int i = 0; i < _Bullets.size(); i++)
		{
			_Epos = _Bullets[i]->getPosition() + _Bullets[i]->getParent()->getPosition();
			if (_box[0] < _Epos.x && _Epos.x < _box[1] && _box[2] < _Epos.y && _Epos.y < _box[3])
			{
				CCLOG("Collision detected!");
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

