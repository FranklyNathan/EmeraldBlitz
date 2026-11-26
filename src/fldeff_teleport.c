#include "global.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fldeff.h"
#include "follower_npc.h"
#include "party_menu.h"
#include "overworld.h"
#include "script.h"
#include "task.h"
#include "constants/field_effects.h"
#include "constants/maps.h"
#include "constants/vars.h"

static u8 GetCurrentGymId(void);
static void FieldCallback_Teleport(void);
static void StartTeleportFieldEffect(void);

// Blitz locks the player into whichever gym the town door rolls, including
// floors that aren't the entrance. Recognize all of them so Teleport is usable
// anywhere inside a gym, and nowhere else.
static u8 GetCurrentGymId(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    switch (map)
    {
    case MAP_RUSTBORO_CITY_GYM:
    case MAP_RUSTBORO_CITY_GYM_VIOLA_EDITION:
        return GYM_ID_RUSTBORO;
    case MAP_DEWFORD_TOWN_GYM:
        return GYM_ID_DEWFORD;
    case MAP_MAUVILLE_CITY_GYM:
        return GYM_ID_MAUVILLE;
    case MAP_LAVARIDGE_TOWN_GYM_1F:
    case MAP_LAVARIDGE_TOWN_GYM_B1F:
        return GYM_ID_LAVARIDGE;
    case MAP_PETALBURG_CITY_GYM:
        return GYM_ID_PETALBURG;
    case MAP_FORTREE_CITY_GYM:
        return GYM_ID_FORTREE;
    case MAP_MOSSDEEP_CITY_GYM:
        return GYM_ID_MOSSDEEP;
    case MAP_SOOTOPOLIS_CITY_GYM_1F:
    case MAP_SOOTOPOLIS_CITY_GYM_B1F:
        return GYM_ID_SOOTOPOLIS;
    default:
        return GYM_ID_NONE;
    }
}

bool32 SetUpFieldMove_Teleport(void)
{
    if (!CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE))
        return FALSE;

    if (GetCurrentGymId() != GYM_ID_NONE)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInForTeleport;
        gPostMenuFieldCallback = FieldCallback_Teleport;
        return TRUE;
    }
    return FALSE;
}

static void FieldCallback_Teleport(void)
{
    u8 currentGym = GetCurrentGymId();

    if (currentGym == GYM_ID_NONE)
        return;

    // The script reads this to avoid rolling the gym we're already in, then
    // reports back through VAR_RESULT. It never touches VAR_RETURN_MAP or the
    // last heal location, so a later win still sends us to the city we came
    // from. Seven badges means there is no other unbeaten gym, so do nothing.
    VarSet(VAR_TELEPORT_CURRENT_GYM, currentGym);
    RunScriptImmediately(EventScript_TeleportToRandomGym);
    if (VarGet(VAR_RESULT) != TRUE)
        return;

    Overworld_ResetStateAfterTeleport();
    FieldEffectStart(FLDEFF_USE_TELEPORT);
    gFieldEffectArguments[0] = (u32)GetCursorSelectionMonId();
}

bool8 FldEff_UseTeleport(void)
{
    u8 taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)StartTeleportFieldEffect >> 16;
    gTasks[taskId].data[9] = (u32)StartTeleportFieldEffect;
    SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT);
    return FALSE;
}

static void StartTeleportFieldEffect(void)
{
    FieldEffectActiveListRemove(FLDEFF_USE_TELEPORT);
    FldEff_TeleportWarpOut();
}
