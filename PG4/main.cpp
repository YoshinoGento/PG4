#include <iostream>
#include <unordered_map>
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

    return 0;
}