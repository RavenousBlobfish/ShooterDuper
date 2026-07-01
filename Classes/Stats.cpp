#include "Stats.h"
#include "HelloWorldScene.h"
#include "Collision.h"
#include "audio/include/AudioEngine.h"

USING_NS_CC;

void Stats::Init()
{
	_visibleSize = Director::getInstance()->getVisibleSize();
	_origin = Director::getInstance()->getVisibleOrigin();

	_health = 100;
	_score = 0;

	_offset = Vec2(-1050, 950);
	_sPos = Vec2(_visibleSize.width / 2 + _origin.x + _offset.x, _visibleSize.height / 2 + _origin.y + _offset.y);

	_Health = Sprite::create("Health.png");
	_Health->setPosition(_sPos);
	_Health->getTexture()->setAliasTexParameters();
	_Health->setScale(5.0f);
	this->addChild(_Health);

	auto HealthBar = Sprite::create("HealthBar.png");
	HealthBar->setPosition(_sPos);
	HealthBar->getTexture()->setAliasTexParameters();
	HealthBar->setScale(5.0f);
	this->addChild(HealthBar);

	_Score = Label::createWithTTF("0", "fonts/pixel.ttf", 150);
	_Score->setPosition(Vec2(_origin.x + _visibleSize.width - 500, _origin.y + _visibleSize.height - 200));
	this->addChild(_Score, 1);
}

void Stats::UpdateScore(int score)
{
	_score += score;
	_Score->setString(std::to_string(_score));
}

void Stats::Hit(float damage)
{
	_health -= damage;
	_Health->setScaleX(_health / 20);
	_Health->setPositionX(-168 * 4.7 * (1.0 - _health / 100) + _sPos.x);
	if (_health <= 0 && !_dead)
	{
		_deathscreen = Sprite::create("DeathScreen.png");
		_deathscreen->setPosition(_sPos - _offset);
		_deathscreen->getTexture()->setAliasTexParameters();
		_deathscreen->setScale(5.0f);
		this->addChild(_deathscreen);

		_ExitButton = MenuItemImage::create(
			"ResetButton.png",
			"HoverResetButton.png",
			CC_CALLBACK_1(Stats::Reset, this));

		_ExitButton->setScale(5.0f);
		_ExitButton->setPosition(Vec2::ZERO);

		static_cast<Sprite*>(_ExitButton->getNormalImage())->getTexture()->setAliasTexParameters();
		static_cast<Sprite*>(_ExitButton->getSelectedImage())->getTexture()->setAliasTexParameters();

		auto menu = Menu::create(_ExitButton, NULL);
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
