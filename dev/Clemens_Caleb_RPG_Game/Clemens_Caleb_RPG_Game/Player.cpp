#include "Player.h"
#include <iostream>

Player::Player(std::string name, int maxHealth)
    : mName(name), mHealth(maxHealth), mMaxHealth(maxHealth), mArmor(0)
{
}

void Player::SetArmor(int amount)
{
    mArmor = amount;
}

int Player::GetArmor() const
{
    return mArmor;
}

void Player::TakeDamage(int damage)
{
    if (damage <= 0) return;

    int blockedDamage = mArmor;
    int actualDamage = damage - blockedDamage;

    if (actualDamage < 1)
    {
        actualDamage = 1;
        blockedDamage = damage - 1;
    }

    mHealth -= actualDamage;

    if (mHealth < 0)
    {
        mHealth = 0;
    }

    if (blockedDamage > 0)
    {
        std::cout << "Your armor blocked "
            << blockedDamage
            << " damage! ";
    }

    std::cout << "You took "
        << actualDamage
        << " damage.\n";
}

int Player::GetHealth() const
{
    return mHealth;
}

void Player::SetHealth(int health)
{
    if (health < 0)
    {
        mHealth = 0;
    }
    else if (health > mMaxHealth)
    {
        mHealth = mMaxHealth;
    }
    else
    {
        mHealth = health;
    }
}

void Player::Heal(int amount)
{
    mHealth += amount;

    if (mHealth > mMaxHealth)
    {
        mHealth = mMaxHealth;
    }
}

void Player::ShowHealth() const
{
    std::cout << mName
        << " Health: "
        << mHealth
        << "/"
        << mMaxHealth
        << "\n";
}
