#include "Collision.h"
#include "cocos2d.h"
#include "Stats.h"
#include "audio/include/AudioEngine.h"
USING_NS_CC;

Collision* Collision::_instance = nullptr;

void Collision::Player(cocos2d::Node* player, bool add)
{
	if (add)
	{
		_Player = player;
		_stats = Stats::create();
		_stats->Init();
		this->addChild(_stats, 0);
	}
	else _Player = nullptr;
}
void Collision::Bullet(cocos2d::Node* bullet, bool add)
{
	if (add)
	{
		_Bullets.push_back(bullet);
		_stats->UpdateScore(-2);
	}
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
	_box[0] = _pos.x - _PlayerHitbox.x / 2;
	_box[1] = _pos.x + _PlayerHitbox.x / 2;
	_box[2] = _pos.y - _PlayerHitbox.y / 2;
	_box[3] = _pos.y + _PlayerHitbox.y / 2;
	

	std::vector<cocos2d::Node*> bullets = _Bullets;
	std::vector<cocos2d::Node*> alienBullets = _AlienBullets;
	std::vector<cocos2d::Node*> aliens = _Aliens;

	for (size_t i = 0; i < alienBullets.size(); i++)
	{
		_EnemyPosition = alienBullets[i]->getPosition();
		if (_box[0] < _EnemyPosition.x && _EnemyPosition.x < _box[1] && _box[2] < _EnemyPosition.y && _EnemyPosition.y < _box[3])
		{
			AudioEngine::play2d("hit.mp3", false, 0.25);
			_stats->Hit(2);
			if (_stats->_health <= 0)
			{
				_Player->removeFromParentAndCleanup(true);
				Collision::getInstance()->Player(_Player, false);

				_instance->unscheduleUpdate();

			}
			Collision::getInstance()->AlienBullet(alienBullets[i], false);
			alienBullets[i]->removeFromParentAndCleanup(true);
		}
	}

	for (size_t i = 0; i < aliens.size(); i++)
	{
		_EnemyPosition = aliens[i]->getPosition();
		if (_box[0] < _EnemyPosition.x && _EnemyPosition.x < _box[1] && _box[2] < _EnemyPosition.y && _EnemyPosition.y < _box[3])
		{
			AudioEngine::play2d("hit.mp3", false, 0.25);
			_stats->Hit(5);
			if (_stats->_health <= 0)
			{
				_Player->removeFromParentAndCleanup(true);
				Collision::getInstance()->Player(_Player, false);

				_instance->unscheduleUpdate();
			}
			Collision::getInstance()->Alien(aliens[i], false);
			aliens[i]->removeFromParentAndCleanup(true);
		}
	}

	aliens = _Aliens;
	for (size_t a = 0; a < aliens.size(); a++)
	{
		_pos = aliens[a]->getPosition();

		_box[0] = _pos.x - _AlienHitbox.x / 2;
		_box[1] = _pos.x + _AlienHitbox.x / 2;
		_box[2] = _pos.y - _AlienHitbox.y / 2;
		_box[3] = _pos.y + _AlienHitbox.y / 2;

		bool alienIsDead = false;
		bullets = _Bullets;
		for (size_t i = 0; i < bullets.size(); i++)
		{
			_EnemyPosition = bullets[i]->getPosition();
			if (_box[0] < _EnemyPosition.x && _EnemyPosition.x < _box[1] && _box[2] < _EnemyPosition.y && _EnemyPosition.y < _box[3])
			{
				alienIsDead = true;
				AudioEngine::play2d("AlienDeath.mp3", false, 0.1);
				Collision::getInstance()->Bullet(bullets[i], false);
				bullets[i]->removeFromParentAndCleanup(true);;
			}
		}

		if (alienIsDead)
		{
			_stats->UpdateScore(10);
			Collision::getInstance()->Alien(aliens[a], false);
			aliens[a]->removeFromParentAndCleanup(true);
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

void Collision::DestroyInstance()
{
	if (_instance != NULL)
	{
		_instance->unscheduleUpdate();
		_instance->removeFromParentAndCleanup(true);
		_instance->release();
		_instance = nullptr;
	}
}

