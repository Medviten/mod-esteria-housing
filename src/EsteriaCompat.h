/*
 * Custom (WHE F-181): stand-ins for the Esteria systems this module calls on Kalibros's core, so it builds on
 * azerothcore-wotlk-256-bit unchanged. Each one behaves as if its system were switched off:
 * - LegacyMgr (mod-esteria-legacy): no discounts, no Legacy credit.
 * - PerkFx: the probes are set and never read.
 * - DigitalInventory (Esteria's digital bags and bank): always empty, so shops stock from bags and bank only.
 * - World PvP (city watch escrow, fence lockpicks): off.
 * - Body shape packets: our client has none (retail looks only), so nothing is sent.
 */

#ifndef ESTERIA_HOUSING_COMPAT_H
#define ESTERIA_HOUSING_COMPAT_H

#include "Define.h"
#include <string_view>
#include <vector>

class Item;
class Player;

enum LegacyBranch : uint8 { LEGACY_HOMESTEADING };
enum LegacyMilestone : uint8 { LEGACY_MILESTONE_DECOR = 3, LEGACY_MILESTONE_WORLD_HOME = 4 };

class LegacyMgr
{
public:
    static LegacyMgr* instance() { static LegacyMgr mgr; return &mgr; }
    void Credit(Player*, uint8, uint32) { }
    void CreditAccount(uint32, uint8, uint32) { }
    bool CreditOnce(Player*, uint8, uint32, LegacyMilestone, uint32) { return false; }
    float ModAccount(uint32, std::string_view) { return 0.0f; }
    uint32 Discounted(Player const*, uint32 price, std::string_view) { return price; }
};
#define sLegacyMgr LegacyMgr::instance()

namespace EsteriaPerkFx
{
    inline bool (*OwnHomeProbe)(Player const*) = nullptr;
    inline bool (*HousingMapProbe)(uint32 mapId) = nullptr;
}

namespace EsteriaCompat
{
    struct DigitalInventory
    {
        bool Failed() const { return false; }
        void DisconnectOnPersistenceFailure(char const*) { }
        void LoadBank() { }
        std::vector<Item*> Items() const { return {}; }
        Item* TakeForShop(uint32) { return nullptr; }
    };

    inline DigitalInventory& Digital(Player*) { static DigitalInventory none; return none; }
}

namespace Acore::WorldPvp
{
    inline bool CanUseBountyEscrow() { return false; }
    struct ItemRef { uint32 entry = 0; };
    inline constexpr ItemRef FenceLockpick{};
}

#endif
