#include "MainMenu.h"
#include "Movement.h"
#include "BackGround.h"
#include "AlienWaves.h"
#include <Collision.h>
#include "audio/include/AudioEngine.h"

USING_NS_CC;

void MainMenu::Init()
{
	AudioEngine::stopAll();
	_menuMusicID = AudioEngine::play2d("SummerSun.mp3", true, 1.0);

	auto visibleSize = Director::getInstance()->getVisibleSize();
	auto origin = Director::getInstance()->getVisibleOrigin();

	auto BackGround1 = BackGround::create();
	BackGround1->Init("BackBase.png", 0.0f, 0.0f);
	this->addChild(BackGround1, 0);

	auto BackGround2 = BackGround::create();
	BackGround2->Init("BackFarStars.png", 20.0f, 0.0f);
	this->addChild(BackGround2, 0);

	auto BackGround5 = BackGround::create();
	BackGround5->Init("BackBlackHole.png", 30.0f, 0.4f);
	this->addChild(BackGround5, 0);

	auto BackGround4 = BackGround::create();
	BackGround4->Init("BackCloseStars.png", 50.0f, 0.0f);
	this->addChild(BackGround4, 0);

	auto BackGround3 = BackGround::create();
	BackGround3->Init("BackNebula.png", 80.0f, 0.6f);
	this->addChild(BackGround3, 0);


	_title = cocos2d::Sprite::create("Title.png");
	_title->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
	_title->getTexture()->setAliasTexParameters();
	_title->setScale(5.0);
	this->addChild(_title, 0);

	auto PlayButton = MenuItemImage::create(
		"PlayButton.png",
		"HoverPlayButton.png",
		CC_CALLBACK_1(MainMenu::StartGame, this));
	PlayButton->setScale(5.0f);
	PlayButton->setPosition(origin.x + visibleSize.width / 8, origin.y + visibleSize.height / 3);

	auto ExitButton = MenuItemImage::create(
		"ExitButton.png",
		"HoverExitButton.png",
		CC_CALLBACK_1(MainMenu::menuCloseCallback, this));
	ExitButton->setScale(5.0f);
	ExitButton->setPosition(origin.x + visibleSize.width / 8, origin.y + visibleSize.height / 5);

	static_cast<Sprite*>(PlayButton->getNormalImage())->getTexture()->setAliasTexParameters();
	static_cast<Sprite*>(PlayButton->getSelectedImage())->getTexture()->setAliasTexParameters();
	static_cast<Sprite*>(ExitButton->getNormalImage())->getTexture()->setAliasTexParameters();
	static_cast<Sprite*>(ExitButton->getSelectedImage())->getTexture()->setAliasTexParameters();

	_menu = Menu::create(PlayButton, ExitButton, NULL);
	_menu->setPosition(Vec2::ZERO);
	this->addChild(_menu, 1);
}

void MainMenu::menuCloseCallback(Ref* pSender)
{
	AudioEngine::play2d("press.mp3", false, 0.5);
	Director::getInstance()->end();
}

void MainMenu::StartGame(Ref* pSender)
{
	AudioEngine::stop(_menuMusicID);
	_previousMusicID = AudioEngine::play2d("press.mp3", false, 0.5);
	AudioEngine::play2d("DrivingForce.mp3", true, 1.0);

	_title->removeFromParentAndCleanup(true);
	_menu->removeFromParentAndCleanup(true);

	auto BackGround6 = BackGround::create();
	BackGround6->Init("BackWind.png", 5000.0f, 0.0f);
	this->addChild(BackGround6, 0);

	auto Aliens = AlienWaves::create();
	Aliens->Init();
	this->addChild(Aliens, 0);

	auto movement = Movement::create();
	movement->Init();
	this->addChild(movement, 0);

	this->addChild(Collision::getInstance());
}