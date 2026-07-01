#include "Movement.h"
#include "Bullet.h"
#include "Collision.h"
#include "audio/include/AudioEngine.h"

USING_NS_CC;

void Movement::Init()
{
    _visibleSize = Director::getInstance()->getVisibleSize();
    _origin = Director::getInstance()->getVisibleOrigin();

    _Spaceship = Sprite::create("Spaceship.png");
    Collision::getInstance()->Player(this, true);

    setPosition(Vec2(_visibleSize.width / 2 + _origin.x, _visibleSize.height / 2 + _origin.y));
    _Spaceship->setScale(scale);

    this->addChild(_Spaceship, 0);
    _Spaceship->getTexture()->setAliasTexParameters();

    _keyboardListener = EventListenerKeyboard::create();
    _keyboardListener->onKeyPressed = [this](EventKeyboard::KeyCode keyCode, Event* event)
        {
            if (keyCode == EventKeyboard::KeyCode::KEY_W)
            {
                _wHeld = true;
                _sHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_S)
            {
                _sHeld = true;
                _wHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_A)
            {
                _aHeld = true;
                _dHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_D)
            {
                _dHeld = true;
                _aHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_ENTER)
            {
                _shooting = true;
            }
        };
    _keyboardListener->onKeyReleased = [this](EventKeyboard::KeyCode keyCode, Event* event)
        {
            if (keyCode == EventKeyboard::KeyCode::KEY_W)
            {
                _wHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_S)
            {
                _sHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_A)
            {
                _aHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_D)
            {
                _dHeld = false;
            }
            if (keyCode == EventKeyboard::KeyCode::KEY_ENTER)
            {
                _shooting = false;
            }
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_keyboardListener, this);

    this->scheduleUpdate();
}

void Movement::update(float delta)
{
	cocos2d::Vec2 net = cocos2d::Vec2(0.0f, 0.0f);
    time += delta;
    _pPos = getPosition();
    _velocity *= pow(0.1f, delta);
    if (_wHeld)
    {
        net.y = 1;
    }
    if (_aHeld)
    {
        net.x = -1;
    }
    if (_sHeld)
    {
        net.y = -1;
    }
    if (_dHeld)
    {
        net.x = 1;
    }
    if (_shooting && time >= cooldown)
    {
        int id = AudioEngine::play2d("shoot.mp3", false, 0.5);

        auto newBulletT = Bullet::create();
        newBulletT->Init(scale, scale);
        newBulletT->setPosition(_pPos + cocos2d::Vec2(17.75f, 14.05f) * scale);
        this->getParent()->addChild(newBulletT, 0);

        auto newBulletB= Bullet::create();
        newBulletB->Init(scale, -scale);
        newBulletB->setPosition(_pPos + cocos2d::Vec2(17.75f, -14.05f) * scale);
        this->getParent()->addChild(newBulletB, 0);
        time = 0.0;
    }
    net.normalize();
    _velocity += net * speed;
    if (_velocity.length() > _maxvel)
    {
		_velocity = _velocity.getNormalized() * _maxvel;
    }
    cocos2d::Vec2 nPos = _velocity * delta + _pPos;
    setPosition(Vec2(std::fmod(nPos.x  + _visibleSize.width + _origin.x, _origin.x + _visibleSize.width), std::fmod(nPos.y + _visibleSize.height + _origin.y, _origin.y + _visibleSize.height)));


}