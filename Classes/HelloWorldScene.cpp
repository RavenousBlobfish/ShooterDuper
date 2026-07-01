#include "HelloWorldScene.h"
#include "MainMenu.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

bool HelloWorld::init()
{
    if ( !Scene::init() )
    {
        return false;
    }

    auto Mmenu = MainMenu::create();
    Mmenu->Init();
    this->addChild(Mmenu, 0);

    return true;
}




