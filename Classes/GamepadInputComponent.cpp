#include "GamepadInputComponent.h"

USING_NS_CC;

void GamepadInputComponent::Init()
{
    auto listener = EventListenerController::create();
    listener->onConnected = CC_CALLBACK_2(GamepadInputComponent::onConnectController, this);
    listener->onDisconnected = CC_CALLBACK_2(GamepadInputComponent::onDisconnectedController, this);
    listener->onKeyDown = CC_CALLBACK_3(GamepadInputComponent::onKeyDown, this);
    listener->onKeyUp = CC_CALLBACK_3(GamepadInputComponent::onKeyUp, this);
    listener->onAxisEvent = CC_CALLBACK_3(GamepadInputComponent::onAxisEvent, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    Controller::startDiscoveryController();

    auto keyListener = cocos2d::EventListenerKeyboard::create();
    keyListener->onKeyPressed = CC_CALLBACK_2(GamepadInputComponent::onKeyboardDown, this);
    keyListener->onKeyReleased = CC_CALLBACK_2(GamepadInputComponent::onKeyboardUp, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyListener, this);
}

void GamepadInputComponent::onKeyboardDown(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event)
{
    switch (keyCode)
    {
    case cocos2d::EventKeyboard::KeyCode::KEY_W:
        m_Y_w = -1.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_S:
        m_Y_s = 1.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_A:
        m_X_a = -1.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_D:
        m_X_d = 1.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_SPACE:
        m_FirePressed = true;
        break;
    default:
        break;
    }
}

void GamepadInputComponent::onKeyboardUp(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event)
{
    switch (keyCode)
    {
    case cocos2d::EventKeyboard::KeyCode::KEY_W:
        m_Y_w = 0.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_S:
        m_Y_s = 0.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_A:
        m_X_a = 0.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_D:
        m_X_d = 0.0f;
        break;
    case cocos2d::EventKeyboard::KeyCode::KEY_SPACE:
        m_FirePressed = false;
        break;
    default:
        break;
    }
}

void GamepadInputComponent::onConnectController(cocos2d::Controller* controller, cocos2d::Event* event)
{    
}

void GamepadInputComponent::onDisconnectedController(cocos2d::Controller* controller, cocos2d::Event* event)
{
}

void GamepadInputComponent::onKeyDown(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event)
{
    //deviceName = controller->getDeviceName();
    //auto _Combo = Label::createWithTTF(deviceName.c_str(), "fonts/pixel.ttf", 50);
    //_Combo->setPosition(Vec2(200, 200));
    //this->addChild(_Combo, 1);

    if (keyCode == Controller::Key::BUTTON_A)
    {
        m_FirePressed = true;
    }
}

void GamepadInputComponent::onKeyUp(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event)
{
    if (keyCode == Controller::Key::BUTTON_A)
    {
        m_FirePressed = false;
    }
}

void GamepadInputComponent::onAxisEvent(cocos2d::Controller* controller, int keyCode, cocos2d::Event* event)
{
    const auto& status = controller->getKeyStatus(keyCode);
    if (keyCode == Controller::Key::JOYSTICK_LEFT_X)
    { 
        m_X = status.value;
    }
    if (keyCode == Controller::Key::JOYSTICK_LEFT_Y)
    {
        m_Y = status.value;
    }
}