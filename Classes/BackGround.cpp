#include "BackGround.h"
#include "cocos2d.h"
USING_NS_CC;

void BackGround::Init(char const* filename, float speed, float offset)
{
	_speed = speed;
	_offset = offset;
	_visibleSize = Director::getInstance()->getVisibleSize();
	_origin = Director::getInstance()->getVisibleOrigin();
	for (int i = 0; i < 2; ++i)
	{
		_BackGround[i] = cocos2d::Sprite::create(filename);
		auto bg = _BackGround[i];
		_length = _BackGround[0]->getContentSize().width * 5.0f;
		bg->setScale(5.0f);
		bg->setPosition(Vec2(_visibleSize.width / 2 + _origin.x + _length * (1.0f + _offset) * i, _visibleSize.height / 2 + _origin.y + 10.0f));
		this->addChild(bg);
		bg->getTexture()->setAliasTexParameters();
	}
	this->scheduleUpdate();
}

void BackGround::update(float delta)
{
	 _BackGround[0]->setPosition(_BackGround[0]->getPosition() - Vec2(delta * _speed,0));
	 _BackGround[1]->setPosition(_BackGround[1]->getPosition() - Vec2(delta * _speed, 0));
	 for (int i = 0; i < 2; i++)
	 {
		 cocos2d::Vec2 bgpos = _BackGround[i]->getPosition();
		 if (bgpos.x < _origin.x - _length / (2.0f - 2.0 * _offset))
		 {
			 _BackGround[i]->setPosition(bgpos + cocos2d::Vec2(_length * 2.0f * (1.0 + _offset), 0));
		 }
	 }
}