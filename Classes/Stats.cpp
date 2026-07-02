#include "Stats.h"
#include "HelloWorldScene.h"
#include "Collision.h"
#include "audio/include/AudioEngine.h"
#include <cmath>

USING_NS_CC;

void Stats::Init()
{
	_visibleSize = Director::getInstance()->getVisibleSize();
	_origin = Director::getInstance()->getVisibleOrigin();

	_health = 100;
	_score = 0;

	_offset = Vec2(-1050, 950);
	_startPosition = Vec2(_visibleSize.width / 2 + _origin.x + _offset.x, _visibleSize.height / 2 + _origin.y + _offset.y);

	_Health = Sprite::create("Health.png");
	_Health->setPosition(_startPosition);
	_Health->getTexture()->setAliasTexParameters();
	_Health->setScale(5.0f);
	this->addChild(_Health);

	auto HealthBar = Sprite::create("HealthBar.png");
	HealthBar->setPosition(_startPosition);
	HealthBar->getTexture()->setAliasTexParameters();
	HealthBar->setScale(5.0f);
	this->addChild(HealthBar);

	_Score = Label::createWithTTF("0", "fonts/pixel.ttf", 150);
	_Score->setPosition(Vec2(_origin.x + _visibleSize.width - 500, _origin.y + _visibleSize.height - 200));
	this->addChild(_Score, 1);

	_Combo = Label::createWithTTF("1.0x", "fonts/pixel.ttf", 150);
	_Combo->setPosition(Vec2(_origin.x + _visibleSize.width - 1200, _origin.y + _visibleSize.height - 200));
	this->addChild(_Combo, 1);

	_ExitButton = MenuItemImage::create(
		"ExitButton.png",
		"HoverExitButton.png",
		CC_CALLBACK_1(Stats::Reset, this));

	_ExitButton->setScale(5.0f);
	_ExitButton->setPosition(Vec2::ZERO);

	static_cast<Sprite*>(_ExitButton->getNormalImage())->getTexture()->setAliasTexParameters();
	static_cast<Sprite*>(_ExitButton->getSelectedImage())->getTexture()->setAliasTexParameters();

	auto menu = Menu::create(_ExitButton, NULL);
	menu->setPosition(_origin.x + _visibleSize.width * 0.9, _origin.y + 200);
	this->addChild(menu, 1);
}

void Stats::UpdateScore(float score)
{
	if (score > 0)
	{
		score;
		_combo;
		_score;
		_score += score * (_combo / 2 + 1);
		_combo += 1;
		_Combo->setString(std::to_string(static_cast<int>(std::floor(_combo / 2 + 1))) + "." + std::to_string(static_cast<int>(fmod(_combo / 2.0f, 1) * 10)) + "x");
	}
	else
	{
		_score += score;
	}
	if (_score < 0) _score = 0;
	_Score->setString(std::to_string(static_cast<int>(_score)));
}

void Stats::Hit(float damage)
{
	_combo = 0;
	_Combo->setString("1.0x");
	_health -= damage;
	_Health->setScaleX(_health / 20);
	_Health->setPositionX(-168 * 4.7 * (1.0 - _health / 100) + _startPosition.x);
	if (_health <= 0 && !_dead)
	{
		AudioEngine::play2d("death.mp3", false, 0.5);
		_deathscreen = Sprite::create("DeathScreen.png");
		_deathscreen->setPosition(_startPosition - _offset);
		_deathscreen->getTexture()->setAliasTexParameters();
		_deathscreen->setScale(5.0f);
		this->addChild(_deathscreen);

		_ExitButton->removeFromParentAndCleanup(true);

		auto ResetButton = MenuItemImage::create(
			"ResetButton.png",
			"HoverResetButton.png",
			CC_CALLBACK_1(Stats::Reset, this));

		ResetButton->setScale(5.0f);
		ResetButton->setPosition(Vec2::ZERO);

		static_cast<Sprite*>(ResetButton->getNormalImage())->getTexture()->setAliasTexParameters();
		static_cast<Sprite*>(ResetButton->getSelectedImage())->getTexture()->setAliasTexParameters();

		auto menu = Menu::create(ResetButton, NULL);
		menu->setPosition(_origin.x + _visibleSize.width / 2, _origin.y + 300);
		this->addChild(menu, 1);

		_Health->setOpacity(0);

		_dead = true;
	}
}

void Stats::Reset(Ref* pSender)
{
	AudioEngine::play2d("press.mp3", false, 0.5);
	auto newScene = HelloWorld::createScene();
	Director::getInstance()->replaceScene(newScene);
	Collision::DestroyInstance();
}
