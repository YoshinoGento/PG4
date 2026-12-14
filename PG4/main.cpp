#include <iostream>
#include <unordered_map>
#include <set>
#include "Weapon.h"

struct WeaponState
{
    bool hasWeapon = false;
    int bulletCount = 0;
};

int main()
{
    std::unordered_map<WeaponId, WeaponState> weaponStates;
    constexpr WeaponId selectedWeapon = WeaponId::Handgun;
    constexpr int pickupBulletCount = 2;

    // 未登録なら { false, 0 } から始め、弾だけを増やす。
    weaponStates[selectedWeapon].bulletCount += pickupBulletCount;

    // 先に拾った弾数を保持して、所持状態だけを変更する。
    weaponStates[selectedWeapon].hasWeapon = true;

    auto itWeapon = weaponStates.find(selectedWeapon);

    if (itWeapon == weaponStates.end())
    {
        std::cout << "Weapon not registered\n";
    }
    else if (!itWeapon->second.hasWeapon)
    {
        std::cout << "Weapon not owned\n";
    }
    else if (itWeapon->second.bulletCount <= 0)
    {
        std::cout << "Out of bullets\n";
    }
    else
    {
        --itWeapon->second.bulletCount;
        std::cout << "Fired\n";
    }

    // 弾は残すため、要素を削除せず所持フラグだけを変更する。
    itWeapon = weaponStates.find(selectedWeapon);
    if (itWeapon != weaponStates.end())
    {
        itWeapon->second.hasWeapon = false;
    }

    // 最終確認では、武器未所持でも残弾を表示する。
    const auto itResult = weaponStates.find(selectedWeapon);
    if (itResult != weaponStates.end())
    {
        const WeaponState& state = itResult->second;

        std::cout << std::boolalpha
            << "Handgun: owned = " << state.hasWeapon
            << ", bullets = " << state.bulletCount << '\n';
    }

    constexpr int enemyA = 101;
	constexpr int enemyB = 205;

    std::set<int> contactCharacters;

    // 接触を確認しだした敵のIDを記録する。
    contactCharacters.insert(enemyA);
    contactCharacters.insert(enemyB);

	std::cout << "\n---- Contact characters ----\n";

    for (int characterId : contactCharacters) 
    {
		std::cout << characterId << '\n';
    }

     
    // 接触通知が重複しても、同じ敵を二重登録しない。
	const auto insertResult = contactCharacters.insert(enemyA);

    std::cout << "Added enemy A again: "
        << std::boolalpha << insertResult.second << '\n';

    std::cout << "Contact count: "
        << contactCharacters.size() << '\n';

    // 敵Aとの接触だけを解除し、敵Bの記録は残す。
    contactCharacters.erase(enemyA);

    std::cout << "--- After enemy A leaves ---\n";

    for (int characterId : contactCharacters)
    {
        std::cout << characterId << '\n';
    }


    return 0;
}