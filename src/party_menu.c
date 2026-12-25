#include "global.h"
#include "malloc.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gfx_sfx_util.h"
#include "battle_interface.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "battle_pyramid_bag.h"
#include "bg.h"
#include "contest.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "evolution_scene.h"
#include "field_control_avatar.h"
#include "field_effect.h"
#include "field_move.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_specials.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "follower_npc.h"
#include "frontier_util.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "item.h"
#include "item_icon.h"
#include "item_menu.h"
#include "item_use.h"
#include "caps.h"
#include "link.h"
#include "link_rfu.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "menu_specialized.h"
#include "metatile_behavior.h"
#include "move_relearner.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_jump.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "reshow_battle_screen.h"
#include "scanline_effect.h"
#include "script.h"
#include "shop.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trade.h"
#include "union_room.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/battle_frontier.h"
#include "constants/field_effects.h"
#include "constants/field_move.h"
#include "constants/form_change_types.h"
#include "constants/item_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "battle_setup.h"

extern const u8 gText_SketchWhichMove[]; // Declared to resolve "undeclared" error

// Forward declare Task_HandleDoodleAbilityInput_Loop
static void Task_HandleDoodleAbilityInput_Loop(u8 taskId);

// Correct MON_DATA_ABILITY to MON_DATA_ABILITY_NUM
#define MON_DATA_ABILITY MON_DATA_ABILITY_CUSTOM

// Ensure declarations for missing functions
extern u8 GetMenuCursorPos(void);
extern void DisplayAbilityOption(u8 index, u16 ability);
extern u8 GetPlayerAbilityChoice(void);

static const u8 sText_Clear[] = _("CLEAR");
static const u8 sText_ItemsCleared[] = _("Items Cleared");
static const u8 sText_ReceivedTheItem[] = _("Received the {STR_VAR_2}.");
static const u8 sText_SwapTheItems[] = _("Swap the items?");
static const u8 sText_ItemsTakenBagFull[] = _("Items taken. The BAG is full.{PAUSE_UNTIL_PRESS}");
static const u8 sText_BagFull[] = _("The BAG is full.{PAUSE_UNTIL_PRESS}");
static const u8 sText_NoItemsHeld[] = _("No items to take.{PAUSE_UNTIL_PRESS}");

static const u8 gText_DoodleWhichAbility[] = _("Doodle which ability?");
static const u8 gText_AbilityChanged[] = _("{STR_VAR_1}'s ability changed!");

static const u8 sText_PlantCloak[] = _("PLANT CLOAK");
static const u8 sText_SandyCloak[] = _("SANDY CLOAK");
static const u8 sText_TrashCloak[] = _("TRASH CLOAK");
static const u8 sText_WhichCloak[] = _("Try on which cloak?");

enum {
    MENU_SUMMARY,
    MENU_SWITCH,
    MENU_CANCEL1,
    MENU_ITEM,
    MENU_GIVE,
    MENU_TAKE_ITEM,
    MENU_MOVE_ITEM,
    MENU_MAIL,
    MENU_TAKE_MAIL,
    MENU_READ,
    MENU_CANCEL2,
    MENU_SHIFT,
    MENU_SEND_OUT,
    MENU_ENTER,
    MENU_NO_ENTRY,
    MENU_STORE,
    MENU_REGISTER,
    MENU_TRADE1,
    MENU_TRADE2,
    MENU_LEVEL_UP_MOVES,
	MENU_EGG_MOVES,
    MENU_TM_MOVES,
    MENU_TUTOR_MOVES,
	MENU_SUB_MOVES,
    MENU_TOSS,
    MENU_EVOLUTION,
    MENU_HEAL,
    MENU_CATALOG_BULB,
    MENU_CATALOG_OVEN,
    MENU_CATALOG_WASHING,
    MENU_CATALOG_FRIDGE,
    MENU_CATALOG_FAN,
    MENU_CATALOG_MOWER,
    MENU_CATALOG_PLANT,
    MENU_CATALOG_SANDY,
    MENU_CATALOG_TRASH,
    MENU_CHANGE_FORM,
    MENU_CHANGE_ABILITY,
    MENU_CLEAR,
    MENU_WITHDRAW,
    MENU_DEPOSIT,
    MENU_BERRY_GIVE,
    MENU_GIVE_ALL,
    MENU_PC_GIVE,
    MENU_PC_TAKE,
    MENU_PC_MOVE,
    MENU_FIELD_MOVES
};

// IDs for the action lists that appear when a party mon is selected
enum {
    ACTIONS_NONE,
    ACTIONS_SWITCH,
    ACTIONS_SHIFT,
    ACTIONS_SEND_OUT,
    ACTIONS_ENTER,
    ACTIONS_NO_ENTRY,
    ACTIONS_STORE,
    ACTIONS_SUMMARY_ONLY,
    ACTIONS_ITEM,
    ACTIONS_MAIL,
    ACTIONS_REGISTER,
    ACTIONS_TRADE,
    ACTIONS_SPIN_TRADE,
    ACTIONS_MOVES_SUB,
    ACTIONS_TAKEITEM_TOSS,
    ACTIONS_ROTOM_CATALOG,
    ACTIONS_BURMY_BINDER,
    ACTIONS_ZYGARDE_CUBE,
    ACTIONS_BERRY,
};

enum {
    PARTY_BOX_LEFT_COLUMN,
    PARTY_BOX_RIGHT_COLUMN,
};

enum {
    TAG_POKEBALL = 1200,
    TAG_POKEBALL_SMALL,
    TAG_STATUS_ICONS,
    TAG_POKEBALL_EVO,
    TAG_POKEBALL_SWITCH,
    TAG_BASKET,
    TAG_PARTY_BERRY_ICON,
};

#define TAG_HELD_ITEM 55120

#define PARTY_PAL_SELECTED     (1 << 0)
#define PARTY_PAL_FAINTED      (1 << 1)
#define PARTY_PAL_TO_SWITCH    (1 << 2)
#define PARTY_PAL_MULTI_ALT    (1 << 3)
#define PARTY_PAL_SWITCHING    (1 << 4)
#define PARTY_PAL_TO_SOFTBOIL  (1 << 5)
#define PARTY_PAL_NO_MON       (1 << 6)
#define PARTY_PAL_UNUSED       (1 << 7)

#define MENU_DIR_DOWN     1
#define MENU_DIR_UP      -1
#define MENU_DIR_RIGHT    2
#define MENU_DIR_LEFT    -2

#define PARTY_MENU_TYPE_ENEMY 13

#define SELECTWINDOW_BURMY_BINDER 10

enum {
    CAN_LEARN_MOVE,
    CANNOT_LEARN_MOVE,
    ALREADY_KNOWS_MOVE,
    CANNOT_LEARN_MOVE_IS_EGG
};

enum {
    // Window ids 0-5 are implicitly assigned to each party Pokémon in InitPartyMenuBoxes
    WIN_MSG = PARTY_SIZE,
};

struct PartyMenuBoxInfoRects
{
    void (*blitFunc)(u8, u8, u8, u8, u8, bool8);
    u8 dimensions[24];
    u8 descTextLeft;
    u8 descTextTop;
    u8 descTextWidth;
    u8 descTextHeight;
};

struct PartyMenuInternal
{
    TaskFunc task;
    MainCallback exitCallback;
    u32 chooseHalf:1;
    u32 showEnemy:1;
    u32 lastSelectedSlot:3;  // Used to return to same slot when going left/right bewtween columns
    u32 spriteIdConfirmPokeball:7;
    u32 spriteIdCancelPokeball:7;
    u32 messageId:14;
    u8 windowId[3];
    u8 actions[8];
    u8 numActions;
    // In vanilla Emerald, only the first 0xB0 hwords (0x160 bytes) are actually used.
    // However, a full 0x100 hwords (0x200 bytes) are allocated.
    // It is likely that the 0x160 value used below is a constant defined by
    // bin2c, the utility used to encode the compressed palette data.
    u16 palBuffer[BG_PLTT_SIZE / sizeof(u16)];
    s16 data[16];
};

struct PartyMenuBox
{
    const struct PartyMenuBoxInfoRects *infoRects;
    const u8 *spriteCoords;
    u8 windowId;
    u8 monSpriteId;
    u8 itemSpriteId;
    u8 pokeballSpriteId;
    u8 statusSpriteId;
};

static IWRAM_DATA s8 sLastPartySlotBeforePc = 0;
static IWRAM_DATA s8 sLastPcSlot = 0;
static IWRAM_DATA bool8 sPartyMenuBerriesOnly = FALSE;
static IWRAM_DATA bool8 sBerryMode = FALSE;
static IWRAM_DATA bool8 sBerryTransitionActive = FALSE;
static IWRAM_DATA u16 sBerryItemIds[PARTY_PC_SLOT_COUNT] = {0};
static IWRAM_DATA u8 sBerryCount = 0;
static IWRAM_DATA s8 sBerryGiveTarget = 0;
static IWRAM_DATA s8 sBerryGiveFromSlot = 0;
static IWRAM_DATA bool8 sBerryGiving = FALSE;
static IWRAM_DATA bool8 sPendingSwitchAfterBerryExit = FALSE;
static IWRAM_DATA bool8 sPendingDepositAfterBerryExit = FALSE;
static IWRAM_DATA bool8 sPendingMoveAfterBerryExit = FALSE;

// EWRAM vars
static EWRAM_DATA struct PartyMenuInternal *sPartyMenuInternal = NULL;
EWRAM_DATA struct PartyMenu gPartyMenu = {0};
static EWRAM_DATA struct PartyMenuBox *sPartyMenuBoxes = NULL;
static EWRAM_DATA u8 *sPartyBgGfxTilemap = NULL;
static EWRAM_DATA u8 *sPartyBgTilemapBuffer = NULL;
EWRAM_DATA bool8 gPartyMenuUseExitCallback = 0;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
static EWRAM_DATA u8 sBerryItemSpriteIds[PARTY_PC_SLOT_COUNT] = {0};
EWRAM_DATA MainCallback gPostMenuFieldCallback = NULL;
static EWRAM_DATA u16 *sSlot1TilemapBuffer = 0; // for switching party slots
static EWRAM_DATA u16 *sSlot2TilemapBuffer = 0; //
EWRAM_DATA u8 gSelectedOrderFromParty[MAX_FRONTIER_PARTY_SIZE] = {0};
static EWRAM_DATA u16 sPartyMenuItemId = 0;
static EWRAM_DATA u8 sSummaryReturnSlot = 0; // Party slot the summary screen was opened from
EWRAM_DATA u8 gBattlePartyCurrentOrder[PARTY_SIZE / 2] = {0}; // bits 0-3 are the current pos of Slot 1, 4-7 are Slot 2, and so on
static EWRAM_DATA u8 sFinalLevel = 0;
static EWRAM_DATA bool8 sReturnToPartyMenuAfterEvo = FALSE;

extern u8 gEnemyPartyCount;

static struct Pokemon *GetPartyMenuParty(void)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_ENEMY)
        return gEnemyParty;
    return gPlayerParty;
}

static u8 GetPartyMenuPartyCount(void)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_ENEMY)
        return gEnemyPartyCount;
    return gPlayerPartyCount;
}

bool8 IsPcSlot(s8 slotId)
{
    return slotId >= PARTY_PC_SLOT_START && slotId < PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT;
}

// Returns the position in Box 1 that PC slot `slotId` shows, or 0xFF if empty.
// PC slots show the first PARTY_PC_SLOT_COUNT non-empty Box 1 positions in order.
u8 GetPcSlotBoxPosition(s8 slotId)
{
    u8 index = slotId - PARTY_PC_SLOT_START;
    u8 boxPos;
    u8 found = 0;

    for (boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
    {
        if (GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], MON_DATA_SANITY_HAS_SPECIES))
        {
            if (found == index)
                return boxPos;
            found++;
        }
    }
    return 0xFF;
}

//Returns the PC slot ID that displays the given Box 1 position, or -1 if that position is not showin in any PC slot
static s8 GetPcSlotForBoxPosition(u8 boxPos)
{
    u8 index = 0;
    u8 boxPos2;

    for (boxPos2 = 0; boxPos2 < IN_BOX_COUNT; boxPos2++)
    {
        if (GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos2], MON_DATA_SANITY_HAS_SPECIES))
        {
            if (boxPos2 == boxPos && index < PARTY_PC_SLOT_COUNT)
                return PARTY_PC_SLOT_START + index;
            index++;
            if (index >= PARTY_PC_SLOT_COUNT)
                break;
        }
    }
    return -1;
}

static bool8 IsPcSlotSelectable(s8 slotId)
{
    if (!IsPcSlot(slotId))
        return FALSE;
    if (sPartyMenuBerriesOnly
        && (gPartyMenu.action == PARTY_ACTION_SWITCH
         || gPartyMenu.action == PARTY_ACTION_SWITCHING
         || gPartyMenu.action == PARTY_ACTION_SOFTBOILED
         || gPartyMenu.action == PARTY_ACTION_CHOOSE_FAINTED_MON))
        return FALSE;
    if (sBerryMode)
    {
        u8 index = slotId - PARTY_PC_SLOT_START;
        return index < sBerryCount;
    }
    return GetPcSlotBoxPosition(slotId) != 0xFF;
}

static s8 GetFirstSelectablePcSlot(void)
{
    s8 i;

    for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
    {
        if (IsPcSlotSelectable(PARTY_PC_SLOT_START + i))
            return PARTY_PC_SLOT_START + i;
    }
    return -1;
}

// Returns the rightmost selectable PC slot id in PC grid row `row` (0 or 1), or -1.
static s8 GetRightmostSelectablePcSlot(u8 row)
{
    s8 col;

    for (col = 2; col >= 0; col--)
    {
        if (IsPcSlotSelectable(PARTY_PC_SLOT_START + 3 * row + col))
            return PARTY_PC_SLOT_START + 3 * row + col;
    }
    return -1;
}

// After toggling berry mode, the cursor may sit on a PC slot that has no
// counterpart in the new display. Move it to the last selectable PC slot,
// or to the first party member if none exist at all.
static void ClampCursorAfterBerryToggle(void)
{
    s8 i;

    if (!IsPcSlot(gPartyMenu.slotId) || IsPcSlotSelectable(gPartyMenu.slotId))
        return;
    for (i = PARTY_PC_SLOT_COUNT - 1; i >= 0; i--)
    {
        if (IsPcSlotSelectable(PARTY_PC_SLOT_START + i))
        {
            gPartyMenu.slotId = PARTY_PC_SLOT_START + i;
            return;
        }
    }
    gPartyMenu.slotId = 0;
}

static u32 GetPartyMenuBoxCount(void)
{
    if (gPartyMenu.layout == PARTY_LAYOUT_SINGLE_PC && !sPartyMenuBerriesOnly)
        return PARTY_SIZE + PARTY_PC_SLOT_COUNT;
    return PARTY_SIZE;
}

// IWRAM common
COMMON_DATA void (*gItemUseCB)(u8, TaskFunc) = NULL;

static void ResetPartyMenu(void);
static void CB2_InitPartyMenu(void);
static void CB2_ReloadPartyMenu(void);
static bool8 ShowPartyMenu(void);
static bool8 ReloadPartyMenu(void);
static void SetPartyMonsAllowedInMinigame(void);
static void ExitPartyMenu(void);
static bool8 AllocPartyMenuBg(void);
static bool8 AllocPartyMenuBgGfx(void);
static void InitPartyMenuWindows(u8);
static void LoadPartyMenuWindows(void);
static void InitPartyMenuBoxes(u8);
static void LoadPartyMenuBoxes(u8);
static void LoadPartyMenuPokeballGfx(void);
static bool8 CreatePartyMonSpritesLoop(void);
static bool8 RenderPartyMenuBoxes(void);
static void CreateCancelConfirmPokeballSprites(void);
static void CreateCancelConfirmWindows(u8);
static void Task_ExitPartyMenu(u8);
static void FreePartyPointers(void);
static void PartyPaletteBufferCopy(u8);
static void DisplayPartyPokemonDataForMultiBattle(u8);
static void LoadPartyBoxPalette(struct PartyMenuBox *, u8);
static void DrawEmptySlot(u8 windowId);
static void DisplayPartyPokemonDataForRelearner(u8);
static void DisplayPartyPokemonDataForContest(u8);
static void DisplayPartyPokemonDataForChooseHalf(u8);
static void DisplayPartyPokemonDataForWirelessMinigame(u8);
static void DisplayPartyPokemonDataForBattlePyramidHeldItem(u8);
static bool8 DisplayPartyPokemonDataForMoveTutorOrEvolutionItem(u8);
static void DisplayPartyPokemonData(u8);
static void DisplayPartyPokemonNickname(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonLevelCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonGenderNidoranCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonHPCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonHPBarCheck(struct Pokemon *, struct PartyMenuBox *);
static void DisplayPartyPokemonDescriptionText(u8, struct PartyMenuBox *, u8);
static bool8 IsMonAllowedInMinigame(u8);
static void DisplayPartyPokemonDataToTeachMove(u8, u16);
static u8 CanTeachMove(struct Pokemon *, u16);
static void DisplayPartyPokemonBarDetail(u8, const u8 *, u8, const u8 *);
static void DisplayPartyPokemonBarDetailToFit(u8 windowId, const u8 *str, u8 color, const u8 *align, u32 width);
static void DisplayPartyPokemonLevel(u8, struct PartyMenuBox *);
static void DisplayPartyPokemonGender(u8, u16, u8 *, struct PartyMenuBox *);
static void DisplayPartyPokemonHP(u16 hp, u16 maxHp, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonMaxHP(u16, struct PartyMenuBox *);
static void DisplayPartyPokemonHPBar(u16, u16, struct PartyMenuBox *);
static void CreatePartyMonIconSpriteParameterized(u16, u32, struct PartyMenuBox *, u8);
static void CreatePartyMonHeldItemSpriteParameterized(u16, u16, struct PartyMenuBox *);
static void CreatePartyMonPokeballSpriteParameterized(u16, u8, struct PartyMenuBox *, bool32);
static void CreatePartyMonStatusSpriteParameterized(u16, u8, struct PartyMenuBox *);
// These next 4 functions are essentially redundant with the above 4
// The only difference is that rather than receive the data directly they retrieve it from the mon struct
static void CreatePartyMonHeldItemSprite(struct Pokemon *, struct PartyMenuBox *);
static void CreatePartyMonPokeballSprite(struct Pokemon *, struct PartyMenuBox *);
static void CreatePartyMonIconSprite(struct Pokemon *, struct PartyMenuBox *, u32);
static void CreatePartyMonStatusSprite(struct Pokemon *, struct PartyMenuBox *);
static u8 CreateSmallPokeballButtonSprite(u8, u8);
static void DrawCancelConfirmButtons(void);
static u8 CreatePokeballButtonSprite(u8, u8);
static void AnimateSelectedPartyIcon(u8, u8, bool8);
static void PartyMenuStartSpriteAnim(u8, u8);
static void Task_HandlePcSwitchAnimation(u8 taskId);
static void StartPartyMenuSwitchSpriteShrink(u8 spriteId);
static void StartPartyMenuSwitchSpriteGrow(u8 spriteId);
static bool8 IsPartyMenuSwitchSpriteAnimDone(u8 spriteId);
static void RefreshPartyMenuBoxAfterSwitchWithGrow(u8 slot);
static u8 GetPartyBoxPaletteFlags(u8, u8);
static bool8 PartyBoxPal_ParnterOrDisqualifiedInArena(u8);
static u8 GetPartyIdFromBattleSlot(u8);
static void Task_ClosePartyMenuAndSetCB2(u8);
static void UpdatePartyToFieldOrder(void);
static void MoveCursorToConfirm(void);
static void HandleChooseMonCancel(u8, s8 *);
static void HandleChooseMonSelection(u8, s8 *);
static void HandleChooseMonSelect(u8, s8 *);
static u16 PartyMenuButtonHandler(s8 *);
static s8 *GetCurrentPartySlotPtr(void);
static bool8 IsSelectedMonNotEgg(u8 *);
static bool8 DoesSelectedMonKnowHM(u8 *);
static void PartyMenuRemoveWindow(u8 *);
static void CB2_SetUpExitToBattleScreen(void);
static void Task_ClosePartyMenuAfterText(u8);
static void TryTutorSelectedMon(u8);
static void TryGiveMailToSelectedMon(u8);
static void TryGiveItemOrMailToSelectedMon(u8);
static void SwitchSelectedMons(u8);
static void TryEnterMonForMinigame(u8, u8);
static void Task_TryCreateSelectionWindow(u8);
static bool8 CreateSelectionWindow(u8);
static void FinishTwoMonAction(u8);
static void CancelParticipationPrompt(u8);
static bool8 DisplayCancelChooseMonYesNo(u8);
static const u8 *GetFacilityCancelString(void);
static void Task_CancelChooseMonYesNo(u8);
static void PartyMenuDisplayYesNoMenu(void);
static void Task_HandleCancelChooseMonYesNoInput(u8);
static void Task_InitSketchMoveMenu(u8 taskId);
static void Task_InitDoodleAbilityMenu(u8 taskId);
static void Task_ReturnToChooseMonAfterText(u8);
static void UpdateCurrentPartySelection(s8 *, s8);
static void UpdatePartySelectionSingleLayout(s8 *, s8);
static void UpdatePartySelectionSinglePcLayout(s8 *, s8);
static bool8 PartyMonCanEvolve(u16, u8);
static s8 GetPcSlotGridTarget(s8, s8);
static s8 GetRightmostSelectablePcSlot(u8);
u8 GetFirstEmptyPartySlot(void);
static u8 GetFirstEmptyBoxPosition(u8 boxId);
static u8 GetPcSlotIndexForNewBoxPosition(u8 boxPos);
static void WithdrawPcMon(u8 partySlot, u8 boxPos);
static void DepositPartyMon(u8 partySlot, u8 boxPos);
static void Task_HandlePcWithdrawAnimation(u8 taskId);
static void Task_HandlePcDepositAnimation(u8 taskId);
static void UpdatePartySelectionDoubleLayout(s8 *, s8);
static s8 GetNewSlotDoubleLayout(s8, s8);
static void PrintMessage(const u8 *);
static void Task_PrintAndWaitForText(u8);
static bool16 IsMonAllowedInPokemonJump(struct Pokemon *);
static bool16 IsMonAllowedInDodrioBerryPicking(struct Pokemon *);
static void Task_CancelParticipationYesNo(u8);
static void Task_HandleCancelParticipationYesNoInput(u8);
static bool8 ShouldUseChooseMonText(void);
static void SetPartyMonFieldSelectionActions(struct Pokemon *, u8);
static void SetPartyMonLearnMoveSelectionActions(struct Pokemon*, u8);
static u8 GetPartyMenuActionsTypeInBattle(struct Pokemon *);
static u8 GetPartySlotEntryStatus(s8);
static void Task_UpdateHeldItemSprite(u8);
static void Task_HandleSelectionMenuInput(u8);
static void UpdatePartyMonHeldItemSprite(struct Pokemon *, struct PartyMenuBox *);
static void UpdatePartyMonHeldItemSpritePC(struct BoxPokemon *, struct PartyMenuBox *);
static void CB2_ShowPokemonSummaryScreen(void);
static void UpdatePartyToBattleOrder(void);
static void SlidePartyMenuBoxOneStep(u8);
static void Task_SlideSelectedSlotsOffscreen(u8);
static void SwitchPartyMon(void);
static void SwitchPcAndPartyMon(u8, u8);
static void DestroyPartyMenuBoxSprites(u8);
static void CreatePartyMonSprites(u8);
static void RefreshPartyMenuBoxAfterSwitch(u8);
static void Task_SlideSelectedSlotsOnscreen(u8);
static void CB2_SelectBagItemToGive(void);
static void CB2_GiveHoldItem(void);
static void CB2_WriteMailToGiveMon(void);
static void Task_SwitchHoldItemsPrompt(u8);
static void Task_GiveHoldItem(u8);
static void Task_SwitchItemsYesNo(u8);
static void Task_HandleSwitchItemsYesNoInput(u8);
static void Task_WriteMailToGiveMonAfterText(u8);
static void CB2_SelectBagItemToGivePC(void);
static void CB2_GiveHoldItemPC(void);
static void Task_GiveHoldItemPC(u8);
static void Task_SwitchItemsYesNoPC(u8);
static void Task_SwitchItemsYesNoPCInput(u8);
static void Task_UpdateHeldItemSpritePC(u8);
static void Task_UpdateTakenItemSpriteAndAwaitNoticeDismissPC(u8);
static void DisplayAlreadyHoldingItemSwitchMessageBox(struct BoxPokemon *, u16, bool8);
static void Task_HandleTossHeldItemYesNoInput(u8);
static void Task_TossHeldItem(u8);
static void Task_TossHeldItemYesNo(u8) __attribute__((used));
static void CB2_ReadHeldMail(void);
static void CB2_ReturnToPartyMenuFromReadingMail(void);
static void CB2_ReturnToPartyMenuFromWritingMail(void);
static void Task_DisplayGaveMailFromPartyMessage(u8);
static void Task_SendMailToPCYesNo(u8);
static void Task_HandleSendMailToPCYesNoInput(u8);
static void Task_LoseMailMessageYesNo(u8);
static void Task_HandleLoseMailMessageYesNoInput(u8);
static bool8 TrySwitchInPokemon(void);
static void Task_SpinTradeYesNo(u8);
static void Task_HandleSpinTradeYesNoInput(u8);
static void Task_CancelAfterAorBPress(u8);
static void DisplayFieldMoveExitAreaMessage(u8);
static void DisplayCantUseFlashMessage(void);
static void DisplayCantUseSurfMessage(void);
static void Task_FieldMoveExitAreaYesNo(u8);
static void Task_HandleFieldMoveExitAreaYesNoInput(u8);
static void Task_FieldMoveWaitForFade(u8);
static u16 GetFieldMoveMonSpecies(void);
static void UpdatePartyMonHPBar(u8, struct Pokemon *);
static void SpriteCB_UpdatePartyMonIcon(struct Sprite *);
static void SpriteCB_BouncePartyMonIcon(struct Sprite *);
static void ShowOrHideHeldItemSprite(u16, struct PartyMenuBox *);
static void CreateHeldItemSpriteForTrade(u8, bool8);
static void SpriteCB_HeldItem(struct Sprite *);
static void SetPartyMonAilmentGfx(struct Pokemon *, struct PartyMenuBox *);
static void UpdatePartyMonAilmentGfx(u8, struct PartyMenuBox *);
static u8 GetPartyLayoutFromBattleType(void);
static void Task_SetSacredAshCB(u8);
static void CB2_ReturnToBagMenu(void);
static void Task_DisplayHPRestoredMessage(u8);
static u16 ItemEffectToMonEv(struct Pokemon *, u8);
static void ItemEffectToStatString(u8, u8 *);
static void ReturnToUseOnWhichMon(u8);
static void SetSelectedMoveForItem(u8);
static void TryUseItemOnMove(u8);
static void Task_LearnedMove(u8);
static void Task_ReplaceMoveYesNo(u8);
static void Task_DoLearnedMoveFanfareAfterText(u8);
static void Task_LearnNextMoveOrClosePartyMenu(u8);
static void Task_TryLearningNextMove(u8);
static void Task_HandleReplaceMoveYesNoInput(u8);
static void Task_ShowSummaryScreenToForgetMove(u8);
static void StopLearningMovePrompt(u8);
static void CB2_ShowSummaryScreenToForgetMove(void);
static void CB2_ReturnToPartyMenuWhileLearningMove(void);
static void Task_ReturnToPartyMenuWhileLearningMove(u8);
static void DisplayPartyMenuForgotMoveMessage(u8);
static void Task_PartyMenuReplaceMove(u8);
static void Task_HandleStopLearningMove(u8 taskId);
static void Task_StopLearningMoveYesNo(u8);
static void Task_HandleStopLearningMoveYesNoInput(u8);
static void Task_TryLearningNextMoveAfterText(u8);
static void BufferMonStatsToTaskData(struct Pokemon *, s16 *);
static void UpdateMonDisplayInfoAfterRareCandy(u8, struct Pokemon *);
static void Task_TryLearnNewMoves(u8);
static void PartyMenuTryEvolution(u8);
static void DisplayMonNeedsToReplaceMove(u8);
static void DisplayMonLearnedMove(u8, u16);
static void UseSacredAsh(u8);
static void Task_SacredAshLoop(u8);
static void Task_SacredAshDisplayHPRestored(u8);
static void GiveItemOrMailToSelectedMon(u8);
static void DisplayItemMustBeRemovedFirstMessage(u8);
static void Task_SwitchItemsFromBagYesNo(u8);
static void CB2_WriteMailToGiveMonFromBag(void);
static void GiveItemToSelectedMon(u8);
static void Task_UpdateHeldItemSpriteAndClosePartyMenu(u8);
static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void);
static bool8 ReturnGiveItemToBagOrPC(u16);
static void Task_DisplayGaveMailFromBagMessage(u8);
static void Task_HandleSwitchItemsFromBagYesNoInput(u8);
static void Task_ValidateChosenHalfParty(u8);
static bool8 GetBattleEntryEligibility(struct Pokemon *);
static bool8 HasPartySlotAlreadyBeenSelected(u8);
static u8 GetBattleEntryLevelCap(void);
static u8 GetMaxBattleEntries(void);
static u8 GetMinBattleEntries(void);
static void Task_ContinueChoosingHalfParty(u8);
static void BufferBattlePartyOrder(u8 *, bool8);
static void BufferBattlePartyOrderBySide(u8 *, u8, u8);
static void Task_InitMultiPartnerPartySlideIn(u8);
static void Task_MultiPartnerPartySlideIn(u8);
static void SlideMultiPartyMenuBoxSpritesOneStep(u8);
static void Task_WaitAfterMultiPartnerPartySlideIn(u8);
static void BufferMonSelection(void);
static void Task_PartyMenuWaitForFade(u8 taskId);
static void Task_ChooseContestMon(u8 taskId);
static void CB2_ChooseContestMon(void);
static void Task_ChoosePartyMon(u8 taskId);
static void Task_ChooseMonForMoveRelearner(u8);
static void CB2_ChooseMonForMoveRelearner(void);
static void Task_BattlePyramidChooseMonHeldItems(u8);
static void ShiftMoveSlot(struct Pokemon *, u8, u8);
static void BlitBitmapToPartyWindow_LeftColumn(u8, u8, u8, u8, u8, bool8);
static void BlitBitmapToPartyWindow_RightColumn(u8, u8, u8, u8, u8, bool8);
static void CursorCb_Summary(u8);
static void CursorCb_Switch(u8);
static void CursorCb_Cancel1(u8);
static void CursorCb_Item(u8);
static void CursorCb_Give(u8);
static void CursorCb_TakeItem(u8);
static void CursorCb_MoveItem(u8);
static void CursorCb_MoveItemPC(u8);
static void CursorCb_PCGive(u8);
static void CursorCb_PCTakeItem(u8);
static void CursorCb_Mail(u8);
static void CursorCb_Read(u8);
static void CursorCb_TakeMail(u8);
static void CursorCb_Cancel2(u8);
static void CursorCb_SendMon(u8);
static void CursorCb_Enter(u8);
static void CursorCb_NoEntry(u8);
static void CursorCb_Store(u8);
static void CursorCb_Register(u8);
static void CursorCb_Trade1(u8);
static void CursorCb_Trade2(u8);
static void CursorCb_Toss(u8);
static void CursorCb_FieldMove(u8);
static void Task_HealPokemon(u8);
static void CursorCb_ChangeLevelUpMoves(u8);
static void CursorCb_ChangeEggMoves(u8);
static void CursorCb_ChangeTMMoves(u8);
static void CursorCb_ChangeTutorMoves(u8);
static void CursorCb_LearnMovesSubMenu(u8);
static void CursorCb_CatalogBulb(u8);
static void CursorCb_CatalogOven(u8);
static void CursorCb_CatalogWashing(u8);
static void CursorCb_CatalogFridge(u8);
static void CursorCb_CatalogFan(u8);
static void CursorCb_CatalogMower(u8);
static void CursorCb_CatalogPlant(u8);
static void CursorCb_CatalogSandy(u8);
static void CursorCb_CatalogTrash(u8);
static void CursorCb_ChangeForm(u8);
static void CursorCb_ChangeAbility(u8);
static void CursorCb_Clear(u8 taskId);
static void CursorCb_Withdraw(u8 taskId);
static void CursorCb_Deposit(u8 taskId);
static void CursorCb_GiveBerry(u8 taskId);
static void CursorCb_GiveAllBerries(u8 taskId);
static void CollectPartyBerries(void);
static void CreateBerrySlotSprites(void);
static void DestroyBerrySlotSprites(void);
static void ToggleBerryMode(u8 taskId);
static void Task_SlidePcBerriesTransition(u8 taskId);
static void Task_HandleBerryGiveAnimation(u8 taskId);
static void DisplayGaveBerriesNotice(u16 itemId, u32 quantity);
static void Task_AfterBerryGiveNotice(u8 taskId);
static void DisplayBerryNotice(const u8 *str);
static void Task_BerrySwapYesNo(u8 taskId);
static void Task_HandleBerrySwapYesNoInput(u8 taskId);
static void Task_ReturnToBerryGiveTargetAfterText(u8 taskId);
static void Task_UpdateHeldItemSpritesAndReturn(u8 taskId);
bool32 SetUpFieldMove_Surf(void);
bool32 SetUpFieldMove_Fly(void);
bool32 SetUpFieldMove_Waterfall(void);
bool32 SetUpFieldMove_Dive(void);

// When the party menu is opened in battle, revert any Mega Evolutions
// for Pokémon that are not currently on the field. This is to ensure
// their party menu sprites are correct, as they should de-Mega on switch-out.
static void RevertInactiveMegas(void)
{
    if (gMain.inBattle)
    {
        u32 i, j;
        for (i = 0; i < gPlayerPartyCount; i++)
        {
            u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
            bool8 isOnField = FALSE;
            for (j = 0; j < gBattlersCount; j++)
            {
                if (GetBattlerSide(j) == B_SIDE_PLAYER && gBattlerPartyIndexes[j] == i)
                {
                    isOnField = TRUE;
                    break;
                }
            }

            if (!isOnField
             && (gSpeciesInfo[species].isMegaEvolution
              || gSpeciesInfo[species].isPrimalReversion
              || gSpeciesInfo[species].isUltraBurst
              || gSpeciesInfo[species].isGigantamax
              || gSpeciesInfo[species].isTeraForm))
                TryRevertPartyMonFormChange(i);
        }
    }
}

static void CursorCb_Evolution(u8 taskId);
static void CursorCb_Heal(u8 taskId);
void TryItemHoldFormChange(struct Pokemon *mon, s8 slotId);
static void ShowMoveSelectWindow(u8 slot);
static void Task_HandleWhichMoveInput(u8 taskId);
static void Task_HideFollowerNPCForTeleport(u8);
static void FieldCallback_RockClimb(void);

// static const data
#include "data/party_menu.h"

static void CollectPartyBerries(void)
{
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];
    sBerryCount = 0;
    for (u16 i = 0; i < pocket->capacity && sBerryCount < PARTY_PC_SLOT_COUNT; i++)
    {
        if (pocket->itemSlots[i].itemId != ITEM_NONE && pocket->itemSlots[i].quantity > 0)
        {
            sBerryItemIds[sBerryCount] = pocket->itemSlots[i].itemId;
            sBerryCount++;
        }
    }
}

static void SpriteCB_BerryBob(struct Sprite *sprite)
{
    sprite->data[0]++;
    if (sprite->data[0] >= 16)
        sprite->data[0] = 0;
    // data[1] is the hover flag (set in SetBerrySlotHover): when set, the berry
    // rests 2px higher and bobs a 3px range from that raised position.
    sprite->y2 = -2 * sprite->data[1] - (2 * sprite->data[1] + 1) * (sprite->data[0] < 8);
}

// Rests the berry 2px higher while its slot is the currently selected (hovered) one.
static void SetBerrySlotHover(u8 berryIndex, bool8 hovered)
{
    if (berryIndex < PARTY_PC_SLOT_COUNT && sBerryItemSpriteIds[berryIndex] != SPRITE_NONE)
        gSprites[sBerryItemSpriteIds[berryIndex]].data[1] = hovered;
}

// Object palette RAM only has 16 slots and the party menu uses most of them,
// so berry icons claim their slots up front. If slots run out, regenerable
// fainted-icon palettes are evicted first.
static void ReserveBerryPalettes(u8 count)
{
    u8 i;

    for (i = 0; i < count; i++)
    {
        if (IndexOfSpritePaletteTag(TAG_PARTY_BERRY_ICON + i) == 0xFF
            && AllocSpritePalette(TAG_PARTY_BERRY_ICON + i) == 0xFF)
            break;
    }

    if (i != count)
    {
        FreeTransientMonIconPalettes();
        for (i = 0; i < count; i++)
        {
            if (IndexOfSpritePaletteTag(TAG_PARTY_BERRY_ICON + i) == 0xFF)
                AllocSpritePalette(TAG_PARTY_BERRY_ICON + i);
        }
    }
}

static void CreateBerrySlotSprites(void)
{
    u8 i;

    ReserveBerryPalettes(min(sBerryCount, PARTY_PC_SLOT_COUNT));

    for (i = 0; i < sBerryCount && i < PARTY_PC_SLOT_COUNT; i++)
    {
        u8 slot = PARTY_PC_SLOT_START + i;
        u16 tag = TAG_PARTY_BERRY_ICON + i;
        struct Sprite *sprite;

        sPartyMenuBoxes[slot].pokeballSpriteId = CreateSprite(&sSpriteTemplate_MenuBasket, sPcSlotSpriteCoords[i][6], sPcSlotSpriteCoords[i][7], 8);
        gSprites[sPartyMenuBoxes[slot].pokeballSpriteId].oam.priority = 1;

        sBerryItemSpriteIds[i] = AddItemIconSpriteWithReservedPal(tag, tag, sBerryItemIds[i]);
        if (sBerryItemSpriteIds[i] == MAX_SPRITES)
        {
            DestroySprite(&gSprites[sPartyMenuBoxes[slot].pokeballSpriteId]);
            sPartyMenuBoxes[slot].pokeballSpriteId = SPRITE_NONE;
            sBerryItemSpriteIds[i] = SPRITE_NONE;
            continue;
        }
        sprite = &gSprites[sBerryItemSpriteIds[i]];
        sprite->x = sPcSlotSpriteCoords[i][0] + 3;
        sprite->y = sPcSlotSpriteCoords[i][1] + 4;
        sprite->oam.priority = 1;
        sprite->callback = SpriteCB_BerryBob;
        if (gPartyMenu.slotId == slot)
            sprite->data[1] = 1;
    }
}

static void DestroyBerrySlotSprites(void)
{
    u8 i;
    for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
    {
        if (sBerryItemSpriteIds[i] != SPRITE_NONE)
        {
            struct Sprite *sprite = &gSprites[sBerryItemSpriteIds[i]];
            if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
            {
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->oam.matrixNum = 0;
            }
            DestroySprite(sprite);
            sBerryItemSpriteIds[i] = SPRITE_NONE;
            FreeSpriteTilesByTag(TAG_PARTY_BERRY_ICON + i);
            FreeSpritePaletteByTag(TAG_PARTY_BERRY_ICON + i);
        }
        u8 slot = PARTY_PC_SLOT_START + i;
        if (sPartyMenuBoxes[slot].pokeballSpriteId != SPRITE_NONE)
        {
            DestroySprite(&gSprites[sPartyMenuBoxes[slot].pokeballSpriteId]);
            sPartyMenuBoxes[slot].pokeballSpriteId = SPRITE_NONE;
        }
    }
}

// In berries-only menus (Elite Four) the bottom-left always shows berries.
// (Re)creates the berry display after the party mon sprites are (re)built.
static void RebuildBerrySlots(void)
{
    u8 i;

    if (!sPartyMenuBerriesOnly)
        return;
    CollectPartyBerries();
    CreateBerrySlotSprites();
    // ReserveBerryPalettes may have called FreeTransientMonIconPalettes,
    // which resets all sprites with fainted palettes back to normal.
    // Re-apply fainted status to party mon sprites (0..5) that were affected.
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sPartyMenuBoxes[i].monSpriteId != SPRITE_NONE
            && GetMonData(&GetPartyMenuParty()[i], MON_DATA_HP) == 0)
        {
            MakeMonIconSpriteFainted(&gSprites[sPartyMenuBoxes[i].monSpriteId]);
        }
    }
}

// When berries run out in berries-only mode, there is no PC display to fall
// back on: blank the berry slots and return the cursor to the party instead.
// Elsewhere this just exits berry mode as before.
static void HandleEmptyBerryDisplay(u8 taskId)
{
    if (!sPartyMenuBerriesOnly)
    {
        ToggleBerryMode(taskId);
        return;
    }
    sBerryMode = TRUE;
    DestroyBerrySlotSprites();
    ClampCursorAfterBerryToggle();
}

// While in berry mode, re-scans the bag for berry types to display and
// rebuilds the berry slots if the set of displayed berries changed (e.g. a
// berry was taken from a party mon and is newly available).
static void TryRefreshBerryDisplay(void)
{
    u8 i;
    u8 prevCount = sBerryCount;
    u16 prevIds[PARTY_PC_SLOT_COUNT];

    if (!sBerryMode || sBerryTransitionActive)
        return;

    for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
        prevIds[i] = sBerryItemIds[i];

    CollectPartyBerries();

    for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
    {
        if (i >= prevCount || i >= sBerryCount || sBerryItemIds[i] != prevIds[i])
        {
            DestroyBerrySlotSprites();
            CreateBerrySlotSprites();
            return;
        }
    }
}

#define BERRY_SLIDE_STEP   8
#define BERRY_SLIDE_TRAVEL 160
#define BERRY_SLIDE_STEPS  (BERRY_SLIDE_TRAVEL / BERRY_SLIDE_STEP)

// Shifts every sprite of one PC-slot display (berries or box mons) by xOffset.
static void SlidePcDisplaySprites(s16 xOffset, bool8 berryDisplay)
{
    u8 i;

    for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
    {
        u8 slot = PARTY_PC_SLOT_START + i;
        if (sPartyMenuBoxes[slot].pokeballSpriteId != SPRITE_NONE)
            gSprites[sPartyMenuBoxes[slot].pokeballSpriteId].x2 = xOffset;
        if (berryDisplay)
        {
            if (sBerryItemSpriteIds[i] != SPRITE_NONE)
                gSprites[sBerryItemSpriteIds[i]].x2 = xOffset;
        }
        else
        {
            if (sPartyMenuBoxes[slot].monSpriteId != SPRITE_NONE)
                gSprites[sPartyMenuBoxes[slot].monSpriteId].x2 = xOffset;
            if (sPartyMenuBoxes[slot].itemSpriteId != SPRITE_NONE)
                gSprites[sPartyMenuBoxes[slot].itemSpriteId].x2 = xOffset;
        }
    }
}

// Slides the current bottom-left display offscreen to the left, swaps it for
// the other display, then slides the new display in from the left, using the
// same per-frame movement as the party menu's Switch animation.
static void Task_SlidePcBerriesTransition(u8 taskId)
{
    bool8 entering = !gTasks[taskId].data[2]; // 0 = entering berry mode, 1 = exiting
    s16 *phase = &gTasks[taskId].data[0];
    s16 *step = &gTasks[taskId].data[1];

    if (*phase == 0)
    {
        // Slide the old display out to the left
        (*step)++;
        SlidePcDisplaySprites(-((s16)*step * BERRY_SLIDE_STEP), entering ? FALSE : TRUE);
        if (*step >= BERRY_SLIDE_STEPS)
        {
            // Swap the display contents while nothing is visible
            u8 i;
            if (entering)
            {
                for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
                    DestroyPartyMenuBoxSprites(PARTY_PC_SLOT_START + i);
                CreateBerrySlotSprites();
                // ReserveBerryPalettes may have called FreeTransientMonIconPalettes,
                // which resets all sprites with fainted palettes back to normal.
                // Re-apply fainted status to party mon sprites (0..5) that were affected.
                for (i = 0; i < PARTY_SIZE; i++)
                {
                    if (sPartyMenuBoxes[i].monSpriteId != SPRITE_NONE
                        && GetMonData(&GetPartyMenuParty()[i], MON_DATA_HP) == 0)
                    {
                        MakeMonIconSpriteFainted(&gSprites[sPartyMenuBoxes[i].monSpriteId]);
                    }
                }
            }
            else
            {
                DestroyBerrySlotSprites();
                for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
                    CreatePartyMonSprites(PARTY_PC_SLOT_START + i);
            }
            SlidePcDisplaySprites(-BERRY_SLIDE_TRAVEL, entering ? TRUE : FALSE);
            *phase = 1;
            *step = 0;
        }
    }
    else
    {
        // Slide the new display in from the left
        s16 xOffset = -BERRY_SLIDE_TRAVEL + ((s16)*step * BERRY_SLIDE_STEP);
        (*step)++;
        SlidePcDisplaySprites(xOffset, entering ? TRUE : FALSE);
        if (*step >= BERRY_SLIDE_STEPS)
        {
            SlidePcDisplaySprites(0, entering ? TRUE : FALSE);
            sBerryTransitionActive = FALSE;
            AnimatePartySlot(gPartyMenu.slotId, 1);
            DestroyTask(taskId);
        }
    }
}

#undef BERRY_SLIDE_STEPS
#undef BERRY_SLIDE_TRAVEL
#undef BERRY_SLIDE_STEP

static void ToggleBerryMode(u8 taskId)
{
    if (sBerryTransitionActive)
        return;
    if (!sBerryMode)
    {
        CollectPartyBerries();
        if (sBerryCount == 0)
        {
            PlaySE(SE_FAILURE);
            return;
        }
        sBerryMode = TRUE;
    }
    else
    {
        sBerryMode = FALSE;
    }
    ClampCursorAfterBerryToggle();
    PlaySE(SE_SELECT);
    sBerryTransitionActive = TRUE;
    u8 animTaskId = CreateTask(Task_SlidePcBerriesTransition, 4);
    gTasks[animTaskId].data[0] = 0;
    gTasks[animTaskId].data[1] = 0;
    gTasks[animTaskId].data[2] = !sBerryMode; // 0 = entering, 1 = exiting
}

// code
static void InitPartyMenu(u8 menuType, u8 layout, u8 partyAction, bool8 keepCursorPos, u8 messageId, TaskFunc task, MainCallback callback)
{
    u16 i;

    ResetPartyMenu();
    sPartyMenuInternal = Alloc(sizeof(struct PartyMenuInternal));
    if (sPartyMenuInternal == NULL)
    {
        SetMainCallback2(callback);
    }
    else
    {
        gPartyMenu.menuType = menuType;
        gPartyMenu.exitCallback = callback;
        gPartyMenu.action = partyAction;
        sPartyMenuInternal->messageId = messageId;
        sPartyMenuInternal->task = task;
        sPartyMenuInternal->exitCallback = NULL;
        sPartyMenuInternal->showEnemy = (menuType == PARTY_MENU_TYPE_ENEMY);
        sPartyMenuInternal->lastSelectedSlot = 0;
        sPartyMenuInternal->spriteIdConfirmPokeball = 0x7F;
        sPartyMenuInternal->spriteIdCancelPokeball = 0x7F;

        if (menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
            sPartyMenuInternal->chooseHalf = TRUE;
        else
            sPartyMenuInternal->chooseHalf = FALSE;

        if (layout != KEEP_PARTY_LAYOUT)
            gPartyMenu.layout = layout;

        // In the Elite Four building the party menu hides the PC box slots. The
        // bottom-left area then shows the player's berries instead — and stays
        // on berries only, because there is no PC display to toggle to.
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD
            && IsInEliteFourArea()
            && gPartyMenu.exitCallback == CB2_ReturnToFieldWithOpenMenu
            && (layout == PARTY_LAYOUT_SINGLE || gPartyMenu.layout == PARTY_LAYOUT_SINGLE_PC))
        {
            gPartyMenu.layout = PARTY_LAYOUT_SINGLE_PC;
            sPartyMenuBerriesOnly = TRUE;
            sBerryMode = TRUE;
        }

        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->data); i++)
            sPartyMenuInternal->data[i] = 0;
        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->windowId); i++)
            sPartyMenuInternal->windowId[i] = WINDOW_NONE;

        if (!keepCursorPos)
            gPartyMenu.slotId = 0;
        else if ((gPartyMenu.layout != PARTY_LAYOUT_SINGLE_PC || !IsPcSlotSelectable(gPartyMenu.slotId))
              && (gPartyMenu.slotId > PARTY_SIZE - 1 || GetMonData(&GetPartyMenuParty()[gPartyMenu.slotId], MON_DATA_SPECIES) == SPECIES_NONE))
            gPartyMenu.slotId = 0;

        if (GetPartyMenuPartyCount() == 0)
            gPartyMenu.slotId = PARTY_SIZE + 1; // Cancel

        gTextFlags.autoScroll = 0;
        if (sPartyMenuInternal->showEnemy)
            CalculateEnemyPartyCount();
        else
            CalculatePlayerPartyCount();

        if (menuType == PARTY_MENU_TYPE_IN_BATTLE)
            RevertInactiveMegas();
        SetMainCallback2(CB2_InitPartyMenu);
    }
}

static void RefreshPartyMenu(void) //Refreshes the party menu without restarting tasks
{
    u16 i;
    for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->data); i++)
        sPartyMenuInternal->data[i] = 0;
    for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->windowId); i++)
        sPartyMenuInternal->windowId[i] = WINDOW_NONE;
    gTextFlags.autoScroll = 0;
    CalculatePlayerPartyCount();
    SetMainCallback2(CB2_ReloadPartyMenu);
}

static void CB2_UpdatePartyMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_PartyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitPartyMenu(void)
{
    while (TRUE)
    {
        if (MenuHelpers_ShouldWaitForLinkRecv() == TRUE || ShowPartyMenu() == TRUE || MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_ReloadPartyMenu(void)
{
    while (TRUE)
    {
        if (MenuHelpers_ShouldWaitForLinkRecv() == TRUE || ReloadPartyMenu() == TRUE || MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static bool8 ShowPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 5:
        if (!MenuHelpers_IsLinkActive())
            ResetTasks();
        gMain.state++;
        break;
    case 6:
        SetPartyMonsAllowedInMinigame();
        gMain.state++;
        break;
    case 7:
        if (!AllocPartyMenuBg())
        {
            ExitPartyMenu();
            return TRUE;
        }
        else
        {
            sPartyMenuInternal->data[0] = 0;
            gMain.state++;
        }
        break;
    case 8:
        if (AllocPartyMenuBgGfx())
            gMain.state++;
        break;
    case 9:
        InitPartyMenuWindows(gPartyMenu.layout);
        gMain.state++;
        break;
    case 10:
        InitPartyMenuBoxes(gPartyMenu.layout);
        sPartyMenuInternal->data[0] = 0;
        gMain.state++;
        break;
    case 11:
        LoadHeldItemIcons();
        gMain.state++;
        break;
    case 12:
        LoadPartyMenuPokeballGfx();
        gMain.state++;
        break;
    case 13:
        LoadPartyMenuAilmentGfx();
        gMain.state++;
        break;
    case 14:
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 15:
        if (CreatePartyMonSpritesLoop())
        {
            sPartyMenuInternal->data[0] = 0;
            RebuildBerrySlots();
            gMain.state++;
        }
        break;
    case 16:
        if (RenderPartyMenuBoxes())
        {
            sPartyMenuInternal->data[0] = 0;
            gMain.state++;
        }
        break;
    case 17:
        CreateCancelConfirmPokeballSprites();
        gMain.state++;
        break;
    case 18:
        CreateCancelConfirmWindows(sPartyMenuInternal->chooseHalf);
        gMain.state++;
        break;
    case 19:
        gMain.state++;
        break;
    case 20:
        CreateTask(sPartyMenuInternal->task, 0);
        DisplayPartyMenuStdMessage(sPartyMenuInternal->messageId);
        gMain.state++;
        break;
    case 21:
        BlendPalettes(PALETTES_ALL, 16, 0);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 22:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlankCB_PartyMenu);
        SetMainCallback2(CB2_UpdatePartyMenu);
        return TRUE;
    }
    return FALSE;
}

static bool8 ReloadPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 5:
        SetPartyMonsAllowedInMinigame();
        gMain.state++;
        break;
    case 6:
        sPartyMenuInternal->data[0] = 0;
        gMain.state++;
        break;
    case 7:
        LoadPartyMenuWindows();
        gMain.state++;
        break;
    case 8:
        LoadPartyMenuBoxes(gPartyMenu.layout);
        sPartyMenuInternal->data[0] = 0;
        gMain.state++;
        break;
    case 9:
        LoadHeldItemIcons();
        gMain.state++;
        break;
    case 10:
        LoadPartyMenuPokeballGfx();
        gMain.state++;
        break;
    case 11:
        LoadPartyMenuAilmentGfx();
        gMain.state++;
        break;
    case 12:
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 13:
        if (CreatePartyMonSpritesLoop())
        {
            sPartyMenuInternal->data[0] = 0;
            RebuildBerrySlots();
            gMain.state++;
        }
        break;
    case 14:
        if (RenderPartyMenuBoxes())
        {
            sPartyMenuInternal->data[0] = 0;
            gMain.state++;
        }
        break;
    case 15:
        CreateCancelConfirmPokeballSprites();
        gMain.state++;
        break;
    case 16:
        CreateCancelConfirmWindows(sPartyMenuInternal->chooseHalf);
        gMain.state++;
        break;
    case 17:
        BlendPalettes(PALETTES_ALL, 16, RGB_WHITEALPHA);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 18:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
        gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlankCB_PartyMenu);
        SetMainCallback2(CB2_UpdatePartyMenu);
        return TRUE;
    }
    return FALSE;
}

static void ExitPartyMenu(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_ExitPartyMenu, 0);
    SetVBlankCallback(VBlankCB_PartyMenu);
    SetMainCallback2(CB2_UpdatePartyMenu);
}

static void Task_ExitPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(gPartyMenu.exitCallback);
        FreePartyPointers();
        DestroyTask(taskId);
    }
}

static void ResetPartyMenu(void)
{
    sPartyMenuInternal = NULL;
    sPartyBgTilemapBuffer = NULL;
    sPartyMenuBoxes = NULL;
    sPartyBgGfxTilemap = NULL;
    sReturnToPartyMenuAfterEvo = FALSE;
    sPartyMenuBerriesOnly = FALSE;
    sBerryMode = FALSE;
    sBerryTransitionActive = FALSE;
    sBerryGiving = FALSE;
    sBerryGiveTarget = 0;
    sBerryGiveFromSlot = -1;
    sPendingSwitchAfterBerryExit = FALSE;
    sPendingDepositAfterBerryExit = FALSE;
    sPendingMoveAfterBerryExit = FALSE;
    sBerryCount = 0;
    for (u8 i = 0; i < PARTY_PC_SLOT_COUNT; i++)
        sBerryItemSpriteIds[i] = SPRITE_NONE;
}

static bool8 AllocPartyMenuBg(void)
{
    sPartyBgTilemapBuffer = Alloc(0x800);
    if (sPartyBgTilemapBuffer == NULL)
        return FALSE;

    memset(sPartyBgTilemapBuffer, 0, 0x800);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sPartyMenuBgTemplates, ARRAY_COUNT(sPartyMenuBgTemplates));
    SetBgTilemapBuffer(1, sPartyBgTilemapBuffer);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(1);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    return TRUE;
}

static bool8 AllocPartyMenuBgGfx(void)
{
    u32 sizeout;

    switch (sPartyMenuInternal->data[0])
    {
    case 0:
        sPartyBgGfxTilemap = malloc_and_decompress(gPartyMenuBg_Gfx, &sizeout);
        LoadBgTiles(1, sPartyBgGfxTilemap, sizeout, 0);
        sPartyMenuInternal->data[0]++;
        break;
    case 1:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            DecompressDataWithHeaderWram(gPartyMenuBg_Tilemap, sPartyBgTilemapBuffer);
            sPartyMenuInternal->data[0]++;
        }
        break;
    case 2:
        LoadPalette(gPartyMenuBg_Pal, BG_PLTT_ID(0), 11 * PLTT_SIZE_4BPP);
        if (sPartyMenuInternal->showEnemy)
        {
            // Inject orange/gold palette colors for FOE menu
            u16 colors[] = {
                RGB(31, 15, 0),  // 14: Orange Text
                RGB(31, 22, 10), // 73: Light Orange
                RGB(25, 12, 0),  // 74: Dark Orange
                RGB(31, 26, 15), // 75: Bright Gold (Selected)
                RGB(28, 18, 5)   // 76: Darker Bright Gold (Selected)
            };
            LoadPalette(&colors[0], BG_PLTT_ID(0) + 28, PLTT_SIZEOF(1));
            LoadPalette(&colors[1], BG_PLTT_ID(4) + 2, PLTT_SIZEOF(1));
            LoadPalette(&colors[2], BG_PLTT_ID(4) + 4, PLTT_SIZEOF(1));
            LoadPalette(&colors[3], BG_PLTT_ID(4) + 6, PLTT_SIZEOF(1));
            LoadPalette(&colors[4], BG_PLTT_ID(4) + 8, PLTT_SIZEOF(1));
        }
        else
        {
            // Inject purple palette colors into unused slots (Player default)
            u16 colors[] = {
                RGB(24, 10, 28), // 14: Purple Text
                RGB(24, 15, 28), // 73: Light Purple
                RGB(18, 10, 22), // 74: Dark Purple
                RGB(28, 20, 31), // 75: Bright Purple (Selected)
                RGB(22, 15, 26)  // 76: Darker Bright Purple (Selected)
            };
            LoadPalette(&colors[0], BG_PLTT_ID(0) + 28, PLTT_SIZEOF(1));
            LoadPalette(&colors[1], BG_PLTT_ID(4) + 2, PLTT_SIZEOF(1));
            LoadPalette(&colors[2], BG_PLTT_ID(4) + 4, PLTT_SIZEOF(1));
            LoadPalette(&colors[3], BG_PLTT_ID(4) + 6, PLTT_SIZEOF(1));
            LoadPalette(&colors[4], BG_PLTT_ID(4) + 8, PLTT_SIZEOF(1));
        }
        CpuCopy16(gPlttBufferUnfaded, sPartyMenuInternal->palBuffer, 11 * PLTT_SIZE_4BPP);
        sPartyMenuInternal->data[0]++;
        break;
    case 3:
        PartyPaletteBufferCopy(4);
        sPartyMenuInternal->data[0]++;
        break;
    case 4:
        PartyPaletteBufferCopy(5);
        sPartyMenuInternal->data[0]++;
        break;
    case 5:
        PartyPaletteBufferCopy(6);
        sPartyMenuInternal->data[0]++;
        break;
    case 6:
        PartyPaletteBufferCopy(7);
        sPartyMenuInternal->data[0]++;
        break;
    case 7:
        PartyPaletteBufferCopy(8);
        sPartyMenuInternal->data[0]++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

static void PartyPaletteBufferCopy(u8 palNum)
{
    u8 offset = PLTT_ID(palNum);
    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(3)], &gPlttBufferUnfaded[offset], PLTT_SIZE_4BPP);
    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(3)], &gPlttBufferFaded[offset], PLTT_SIZE_4BPP);
}

static void FreePartyPointers(void)
{
    if (sPartyMenuInternal)
        Free(sPartyMenuInternal);
    sPartyMenuInternal = NULL;
    if (sPartyBgTilemapBuffer)
        Free(sPartyBgTilemapBuffer);
    sPartyBgTilemapBuffer = NULL;
    if (sPartyBgGfxTilemap)
        Free(sPartyBgGfxTilemap);
    sPartyBgGfxTilemap = NULL;
    if (sPartyMenuBoxes)
        Free(sPartyMenuBoxes);
    sPartyMenuBoxes = NULL;
    FreeAllWindowBuffers();
}

static void InitPartyMenuBoxes(u8 layout)
{
    // Boxes are indexed by slot id, which can reach PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT - 1.
    sPartyMenuBoxes = Alloc(sizeof(struct PartyMenuBox[PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT]));
    LoadPartyMenuBoxes(layout);
}

static void LoadPartyMenuBoxes(u8 layout)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        sPartyMenuBoxes[i].infoRects = &sPartyBoxInfoRects[PARTY_BOX_RIGHT_COLUMN];
        sPartyMenuBoxes[i].spriteCoords = sPartyMenuSpriteCoords[layout][i];
        sPartyMenuBoxes[i].windowId = i;
        sPartyMenuBoxes[i].monSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].itemSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].pokeballSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].statusSpriteId = SPRITE_NONE;
    }
    // The first party mon goes in the left column
    sPartyMenuBoxes[0].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];

    if (layout == PARTY_LAYOUT_MULTI_SHOWCASE)
        sPartyMenuBoxes[3].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];
    else if (layout != PARTY_LAYOUT_SINGLE && layout != PARTY_LAYOUT_SINGLE_PC)
        sPartyMenuBoxes[1].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];

    if (layout == PARTY_LAYOUT_SINGLE_PC)
    {
        // PC box slots have no windows; their windowId is unused (set to WIN_MSG).
        for (i = 0; i < PARTY_PC_SLOT_COUNT; i++)
        {
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].infoRects = &sPartyBoxInfoRects[PARTY_BOX_RIGHT_COLUMN];
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].spriteCoords = sPcSlotSpriteCoords[i];
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].windowId = WIN_MSG;
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].monSpriteId = SPRITE_NONE;
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].itemSpriteId = SPRITE_NONE;
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].pokeballSpriteId = SPRITE_NONE;
            sPartyMenuBoxes[PARTY_PC_SLOT_START + i].statusSpriteId = SPRITE_NONE;
        }
    }
}

static void RenderPartyMenuBox(u8 slot)
{
    if (slot >= PARTY_SIZE)
        return; // Confirm/Cancel and PC box slots are not rendered as party windows (PC slots are handled by CreatePartyMonSprites)

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        DisplayPartyPokemonDataForMultiBattle(slot);
        if (gMultiPartnerParty[slot - MULTI_PARTY_SIZE].species == SPECIES_NONE)
            LoadPartyBoxPalette(&sPartyMenuBoxes[slot], PARTY_PAL_NO_MON);
        else
            LoadPartyBoxPalette(&sPartyMenuBoxes[slot], PARTY_PAL_MULTI_ALT);
        CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(2);
    }
    else if (GetPartyMenuPartyCount() != 0)
    {
        if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_SPECIES) == SPECIES_NONE)
        {
            DrawEmptySlot(sPartyMenuBoxes[slot].windowId);
            LoadPartyBoxPalette(&sPartyMenuBoxes[slot], PARTY_PAL_NO_MON);
            CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        }
        else
        {
            if (gPartyMenu.menuType == PARTY_MENU_TYPE_MOVE_RELEARNER)
                DisplayPartyPokemonDataForRelearner(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CONTEST)
                DisplayPartyPokemonDataForContest(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
                DisplayPartyPokemonDataForChooseHalf(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_MINIGAME)
                DisplayPartyPokemonDataForWirelessMinigame(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_ENEMY)
                DisplayPartyPokemonData(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
                DisplayPartyPokemonDataForBattlePyramidHeldItem(slot);
            else if (!DisplayPartyPokemonDataForMoveTutorOrEvolutionItem(slot))
                DisplayPartyPokemonData(slot);

            if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
                AnimatePartySlot(slot, 0);
            else if (gPartyMenu.slotId == slot)
                AnimatePartySlot(slot, 1);
            else
                AnimatePartySlot(slot, 0);
        }
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(0);
    }
}

static void DisplayPartyPokemonData(u8 slot)
{
    if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_IS_EGG))
    {
        sPartyMenuBoxes[slot].infoRects->blitFunc(sPartyMenuBoxes[slot].windowId, 0, 0, 0, 0, TRUE);
        DisplayPartyPokemonNickname(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
    }
    else
    {
        sPartyMenuBoxes[slot].infoRects->blitFunc(sPartyMenuBoxes[slot].windowId, 0, 0, 0, 0, FALSE);
        DisplayPartyPokemonNickname(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonLevelCheck(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonGenderNidoranCheck(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonHPCheck(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonMaxHPCheck(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonHPBarCheck(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot]);
    }
}

static void DisplayPartyPokemonDescriptionData(u8 slot, u8 stringID)
{
    struct Pokemon *mon = &gPlayerParty[slot];

    sPartyMenuBoxes[slot].infoRects->blitFunc(sPartyMenuBoxes[slot].windowId, 0, 0, 0, 0, TRUE);
    DisplayPartyPokemonNickname(mon, &sPartyMenuBoxes[slot], 0);
    if (!GetMonData(mon, MON_DATA_IS_EGG))
    {
        DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonGenderNidoranCheck(mon, &sPartyMenuBoxes[slot], 0);
    }
    DisplayPartyPokemonDescriptionText(stringID, &sPartyMenuBoxes[slot], 0);
}

static void DisplayPartyPokemonDataForChooseHalf(u8 slot)
{
    u8 i;
    struct Pokemon *mon = &gPlayerParty[slot];
    u8 *order = gSelectedOrderFromParty;

    if (!GetBattleEntryEligibility(mon))
    {
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE);
        return;
    }
    else
    {
        for (i = 0; i < GetMaxBattleEntries(); i++)
        {
            if (order[i] != 0 && (order[i] - 1) == slot)
            {
                DisplayPartyPokemonDescriptionData(slot, i + PARTYBOX_DESC_FIRST);
                return;
            }
        }
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE_3);
    }
}

static void DisplayPartyPokemonDataForContest(u8 slot)
{
    switch (GetContestEntryEligibility(&gPlayerParty[slot]))
    {
    case CANT_ENTER_CONTEST:
    case CANT_ENTER_CONTEST_EGG:
    case CANT_ENTER_CONTEST_FAINTED:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE);
        break;
    case CAN_ENTER_CONTEST_EQUAL_RANK:
    case CAN_ENTER_CONTEST_HIGH_RANK:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE);
        break;
    }
}

static void DisplayPartyPokemonDataForRelearner(u8 slot)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    bool32 hasMoves = FALSE;

    switch (gMoveRelearnerState)
    {
    case MOVE_RELEARNER_EGG_MOVES:
        hasMoves = HasRelearnerEggMoves(mon);
        break;
    case MOVE_RELEARNER_TM_MOVES:
        hasMoves = HasRelearnerTMMoves(mon);
        break;
    case MOVE_RELEARNER_TUTOR_MOVES:
        hasMoves = HasRelearnerTutorMoves(mon);
        break;
    default:
        hasMoves = HasRelearnerLevelUpMoves(mon);
        break;
    }

    u32 desc = (hasMoves ? PARTYBOX_DESC_ABLE_2 : PARTYBOX_DESC_NOT_ABLE_2);
    DisplayPartyPokemonDescriptionData(slot, desc);
}

static void DisplayPartyPokemonDataForWirelessMinigame(u8 slot)
{
    if (IsMonAllowedInMinigame(slot) == TRUE)
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE);
    else
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE);
}

static void DisplayPartyPokemonDataForBattlePyramidHeldItem(u8 slot)
{
    if (GetMonData(&gPlayerParty[slot], MON_DATA_HELD_ITEM))
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_HAVE);
    else
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_DONT_HAVE);
}

// Returns TRUE if teaching move or cant evolve with item (i.e. description data is shown), FALSE otherwise
static bool8 DisplayPartyPokemonDataForMoveTutorOrEvolutionItem(u8 slot)
{
    struct Pokemon *currentPokemon = &gPlayerParty[slot];
    u16 item = gSpecialVar_ItemId;

    if (gPartyMenu.action == PARTY_ACTION_MOVE_TUTOR)
    {
        gSpecialVar_Result = FALSE;
        DisplayPartyPokemonDataToTeachMove(slot, gSpecialVar_0x8005);
    }
    else
    {
        if (gPartyMenu.action != PARTY_ACTION_USE_ITEM)
            return FALSE;

        switch (CheckIfItemIsTMHMOrEvolutionStone(item))
        {
        default:
            return FALSE;
        case 1: // TM/HM
            DisplayPartyPokemonDataToTeachMove(slot, ItemIdToBattleMoveId(item));
            break;
        case 2: // Evolution stone
            if (!GetMonData(currentPokemon, MON_DATA_IS_EGG) && GetEvolutionTargetSpecies(currentPokemon, EVO_MODE_ITEM_CHECK, item, NULL, NULL, CHECK_EVO) != SPECIES_NONE)
                return FALSE;
            DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NO_USE);
            break;
        }
    }
    return TRUE;
}

static void DisplayPartyPokemonDataToTeachMove(u8 slot, u16 move)
{
    switch (CanTeachMove(&gPlayerParty[slot], move))
    {
    case CANNOT_LEARN_MOVE:
    case CANNOT_LEARN_MOVE_IS_EGG:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE_2);
        break;
    case ALREADY_KNOWS_MOVE:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_LEARNED);
        break;
    default:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE_2);
        break;
    }
}

static void DisplayPartyPokemonDataForMultiBattle(u8 slot)
{
    struct PartyMenuBox *menuBox = &sPartyMenuBoxes[slot];
    u8 actualSlot = slot - MULTI_PARTY_SIZE;

    if (gMultiPartnerParty[actualSlot].species == SPECIES_NONE)
    {
        DrawEmptySlot(menuBox->windowId);
    }
    else
    {
        menuBox->infoRects->blitFunc(menuBox->windowId, 0, 0, 0, 0, FALSE);
        StringCopy(gStringVar1, gMultiPartnerParty[actualSlot].nickname);
        StringGet_Nickname(gStringVar1);
        ConvertInternationalPlayerName(gStringVar1);
        DisplayPartyPokemonBarDetailToFit(menuBox->windowId, gStringVar1, 0, menuBox->infoRects->dimensions, 50);
        DisplayPartyPokemonLevel(gMultiPartnerParty[actualSlot].level, menuBox);
        DisplayPartyPokemonGender(gMultiPartnerParty[actualSlot].gender, gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].nickname, menuBox);
        DisplayPartyPokemonHP(gMultiPartnerParty[actualSlot].hp, gMultiPartnerParty[actualSlot].maxhp, menuBox);
        DisplayPartyPokemonMaxHP(gMultiPartnerParty[actualSlot].maxhp, menuBox);
        DisplayPartyPokemonHPBar(gMultiPartnerParty[actualSlot].hp, gMultiPartnerParty[actualSlot].maxhp, menuBox);
    }
}

static bool8 RenderPartyMenuBoxes(void)
{
    u8 slot = sPartyMenuInternal->data[0];
    if (slot >= PARTY_SIZE)
        slot += PARTY_PC_SLOT_START - PARTY_SIZE; // map iteration index to PC slot ids (8..13)
    RenderPartyMenuBox(slot);
    if (++sPartyMenuInternal->data[0] == GetPartyMenuBoxCount())
        return TRUE;
    else
        return FALSE;
}

static u8 *GetPartyMenuBgTile(u16 tileId)
{
    return &sPartyBgGfxTilemap[tileId << 5];
}

static void CreatePartyMonSprites(u8 slot)
{
    u8 actualSlot;

    if (IsPcSlot(slot))
    {
        u8 boxPos = GetPcSlotBoxPosition(slot);
        if (boxPos != 0xFF)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];
            u16 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);
            u32 personality = GetBoxMonData(boxMon, MON_DATA_PERSONALITY);
            CreatePartyMonIconSpriteParameterized(species, personality, &sPartyMenuBoxes[slot], 1);
            CreatePartyMonHeldItemSpriteParameterized(species, GetBoxMonData(boxMon, MON_DATA_HELD_ITEM), &sPartyMenuBoxes[slot]);
            gSprites[sPartyMenuBoxes[slot].itemSpriteId].oam.priority = 1;
            CreatePartyMonPokeballSpriteParameterized(species, GetBoxMonData(boxMon, MON_DATA_LEVEL), &sPartyMenuBoxes[slot], GetBoxMonData(boxMon, MON_DATA_HP) == 0);
            gSprites[sPartyMenuBoxes[slot].pokeballSpriteId].oam.priority = 1;
            if (GetBoxMonData(boxMon, MON_DATA_HP) == 0)
                MakeMonIconSpriteFainted(&gSprites[sPartyMenuBoxes[slot].monSpriteId]);
        }
    }
    else if (slot >= PARTY_SIZE)
    {
        // Confirm/Cancel slots have no sprites
    }
    else if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        u8 status;
        actualSlot = slot - MULTI_PARTY_SIZE;

        if (gMultiPartnerParty[actualSlot].species != SPECIES_NONE)
        {
            CreatePartyMonIconSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].personality, &sPartyMenuBoxes[slot], 0);
            CreatePartyMonHeldItemSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].heldItem, &sPartyMenuBoxes[slot]);
            CreatePartyMonPokeballSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].level, &sPartyMenuBoxes[slot], gMultiPartnerParty[actualSlot].hp == 0);
            if (gMultiPartnerParty[actualSlot].hp == 0)
                status = AILMENT_FNT;
            else
                status = GetAilmentFromStatus(gMultiPartnerParty[actualSlot].status);
            CreatePartyMonStatusSpriteParameterized(gMultiPartnerParty[actualSlot].species, status, &sPartyMenuBoxes[slot]);
        }
    }
    else if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        CreatePartyMonIconSprite(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot], slot);
        CreatePartyMonHeldItemSprite(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot]);
        CreatePartyMonPokeballSprite(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot]);
        CreatePartyMonStatusSprite(&GetPartyMenuParty()[slot], &sPartyMenuBoxes[slot]);
    }
}

static bool8 CreatePartyMonSpritesLoop(void)
{
    u8 slot = sPartyMenuInternal->data[0];
    if (slot >= PARTY_SIZE)
        slot += PARTY_PC_SLOT_START - PARTY_SIZE; // map iteration index to PC slot ids (8..13)
    CreatePartyMonSprites(slot);
    if (++sPartyMenuInternal->data[0] == GetPartyMenuBoxCount())
        return TRUE;
    else
        return FALSE;
}

static void CreateCancelConfirmPokeballSprites(void)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
    {
        // The showcase has no Cancel/Confirm buttons
        FillBgTilemapBufferRect(1, 14, 23, 17, 7, 2, 1);
    }
    else
    {
        if (sPartyMenuInternal->chooseHalf)
        {
            sPartyMenuInternal->spriteIdConfirmPokeball = CreateSmallPokeballButtonSprite(0xBF, 0x88);
            DrawCancelConfirmButtons();
            sPartyMenuInternal->spriteIdCancelPokeball = CreateSmallPokeballButtonSprite(0xBF, 0x98);
        }
        else
        {
            sPartyMenuInternal->spriteIdCancelPokeball = CreatePokeballButtonSprite(198, 148);
        }
        AnimatePartySlot(gPartyMenu.slotId, 1);
    }
}

void AnimatePartySlot(u8 slot, u8 animNum)
{
    u8 spriteId;

    switch (slot)
    {
    default:
        if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            LoadPartyBoxPalette(&sPartyMenuBoxes[slot], GetPartyBoxPaletteFlags(slot, animNum));
            AnimateSelectedPartyIcon(sPartyMenuBoxes[slot].monSpriteId, animNum, FALSE);
            PartyMenuStartSpriteAnim(sPartyMenuBoxes[slot].pokeballSpriteId, animNum);
        }
        return;
    case PARTY_PC_SLOT_START:
    case PARTY_PC_SLOT_START + 1:
    case PARTY_PC_SLOT_START + 2:
    case PARTY_PC_SLOT_START + 3:
    case PARTY_PC_SLOT_START + 4:
    case PARTY_PC_SLOT_START + 5:
        if (IsPcSlotSelectable(slot))
        {
            u16 pokeballTag = sBerryMode ? TAG_BASKET : TAG_POKEBALL;
            gSprites[sPartyMenuBoxes[slot].pokeballSpriteId].oam.paletteNum = IndexOfSpritePaletteTag(pokeballTag);
            if (sPartyMenuBoxes[slot].monSpriteId != SPRITE_NONE)
                AnimateSelectedPartyIcon(sPartyMenuBoxes[slot].monSpriteId, animNum, TRUE);
            if (sBerryMode)
                SetBerrySlotHover(slot - PARTY_PC_SLOT_START, animNum != 0);
            PartyMenuStartSpriteAnim(sPartyMenuBoxes[slot].pokeballSpriteId, animNum);
        }
        return;
    case PARTY_SIZE: // Confirm
        if (animNum == 0)
            SetBgTilemapPalette(1, 23, 16, 7, 2, 1);
        else
            SetBgTilemapPalette(1, 23, 16, 7, 2, 2);
        spriteId = sPartyMenuInternal->spriteIdConfirmPokeball;
        break;
    case PARTY_SIZE + 1: // Cancel
        // The position of the Cancel button changes if Confirm is present
        if (!sPartyMenuInternal->chooseHalf)
        {
            if (animNum == 0)
                SetBgTilemapPalette(1, 23, 17, 7, 2, 1);
            else
                SetBgTilemapPalette(1, 23, 17, 7, 2, 2);
        }
        else if (animNum == 0)
        {
            SetBgTilemapPalette(1, 23, 18, 7, 2, 1);
        }
        else
        {
            SetBgTilemapPalette(1, 23, 18, 7, 2, 2);
        }
        spriteId = sPartyMenuInternal->spriteIdCancelPokeball;
        break;
    }
    PartyMenuStartSpriteAnim(spriteId, animNum);
    ScheduleBgCopyTilemapToVram(1);
}

static u8 GetPartyBoxPaletteFlags(u8 slot, u8 animNum)
{
    u8 palFlags = 0;

    if (animNum == 1)
        palFlags |= PARTY_PAL_SELECTED;
    if (IsPcSlot(slot))
    {
        u8 boxPos = GetPcSlotBoxPosition(slot);
        if (boxPos != 0xFF && GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], MON_DATA_HP) == 0)
            palFlags |= PARTY_PAL_FAINTED;
    }
    else if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_HP) == 0)
        palFlags |= PARTY_PAL_FAINTED;
    if (PartyBoxPal_ParnterOrDisqualifiedInArena(slot) == TRUE || sPartyMenuInternal->showEnemy)
        palFlags |= PARTY_PAL_MULTI_ALT;
    if (gPartyMenu.action == PARTY_ACTION_SWITCHING)
        palFlags |= PARTY_PAL_SWITCHING;
    if (gPartyMenu.action == PARTY_ACTION_SWITCH)
    {
        if (slot == gPartyMenu.slotId || slot == gPartyMenu.slotId2)
            palFlags |= PARTY_PAL_TO_SWITCH;
    }
    if (gPartyMenu.action == PARTY_ACTION_SOFTBOILED && slot == gPartyMenu.slotId )
        palFlags |= PARTY_PAL_TO_SOFTBOIL;

    return palFlags;
}

static bool8 PartyBoxPal_ParnterOrDisqualifiedInArena(u8 slot)
{
    if (gPartyMenu.layout == PARTY_LAYOUT_MULTI && (slot == 1 || slot == 4 || slot == 5))
        return TRUE;

    if (slot < MULTI_PARTY_SIZE && (gBattleTypeFlags & BATTLE_TYPE_ARENA) && gMain.inBattle && (gBattleStruct->arenaLostPlayerMons >> GetPartyIdFromBattleSlot(slot) & 1))
        return TRUE;

    return FALSE;
}

static void DrawCancelConfirmButtons(void)
{
    CopyToBgTilemapBufferRect_ChangePalette(1, sConfirmButton_Tilemap, 23, 16, 7, 2, 17);
    CopyToBgTilemapBufferRect_ChangePalette(1, sCancelButton_Tilemap, 23, 18, 7, 2, 17);
    ScheduleBgCopyTilemapToVram(1);
}

bool8 IsMultiBattle(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_MULTI && IsDoubleBattle() && gMain.inBattle)
        return TRUE;
    else
        return FALSE;
}

static void SwapPartyPokemon(struct Pokemon *mon1, struct Pokemon *mon2)
{
    struct Pokemon *temp = Alloc(sizeof(struct Pokemon));

    *temp = *mon1;
    *mon1 = *mon2;
    *mon2 = *temp;

    Free(temp);
}

static void Task_ClosePartyMenu(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ClosePartyMenuAndSetCB2;
}

static void Task_ClosePartyMenuAndSetCB2(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE && !sPartyMenuInternal->showEnemy)
            UpdatePartyToFieldOrder();

        if (sPartyMenuInternal->exitCallback != NULL)
            SetMainCallback2(sPartyMenuInternal->exitCallback);
        else
            SetMainCallback2(gPartyMenu.exitCallback);

        ResetSpriteData();
        FreePartyPointers();
        DestroyTask(taskId);
    }
}

u8 GetCursorSelectionMonId(void)
{
    return gPartyMenu.slotId;
}

u8 GetPartyMenuType(void)
{
    return gPartyMenu.menuType;
}

void Task_HandleChooseMonInput(u8 taskId)
{
    if (!gPaletteFade.active && MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        s8 *slotPtr = GetCurrentPartySlotPtr();

        if (sBerryTransitionActive)
            return;

        if (sPendingSwitchAfterBerryExit)
        {
            sPendingSwitchAfterBerryExit = FALSE;
            CursorCb_Switch(taskId);
            return;
        }

        if (sPendingDepositAfterBerryExit)
        {
            sPendingDepositAfterBerryExit = FALSE;
            CursorCb_Deposit(taskId);
            return;
        }

        if (sPendingMoveAfterBerryExit)
        {
            sPendingMoveAfterBerryExit = FALSE;
            CursorCb_MoveItem(taskId);
            return;
        }

        if (sBerryGiving)
        {
            // Don't allow Select or L shortcuts while selecting a berry target
        }
        else if (JOY_NEW(SELECT_BUTTON) && gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD)
        {
            if (gPartyMenu.action != PARTY_ACTION_USE_ITEM)
            {
                gSpecialVar_ItemId = ITEM_RARE_CANDY;
                gItemUseCB = ItemUseCB_RareCandy;
            }
            HandleChooseMonSelect(taskId, slotPtr);
            return;
        }
        else if (JOY_NEW(L_BUTTON) && gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD
            && gPartyMenu.layout == PARTY_LAYOUT_SINGLE_PC
            && !sPartyMenuBerriesOnly
            && gPartyMenu.action != PARTY_ACTION_SWITCH
            && gPartyMenu.action != PARTY_ACTION_SWITCHING)
        {
            // Berries are only accessible from the overworld pause menu,
            // not when the party menu was opened for item use, daycare, etc.
            if (gPartyMenu.exitCallback == CB2_ReturnToFieldWithOpenMenu)
            {
                if (*slotPtr < PARTY_SIZE)
                    sBerryGiveTarget = *slotPtr;
                ToggleBerryMode(taskId);
            }
            return;
        }

        switch (PartyMenuButtonHandler(slotPtr))
        {
        case A_BUTTON:
            HandleChooseMonSelection(taskId, slotPtr);
            break;
        case B_BUTTON:
            if (sBerryGiving)
            {
                PlaySE(SE_SELECT);
                sBerryGiving = FALSE;
                sBerryGiveFromSlot = -1;
                gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
                DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            }
            else if (sBerryMode && gPartyMenu.layout == PARTY_LAYOUT_SINGLE_PC)
            {
                PlaySE(SE_SELECT);
                Task_ClosePartyMenu(taskId);
            }
            else
            {
                HandleChooseMonCancel(taskId, slotPtr);
            }
            break;
        case START_BUTTON:
            if (sPartyMenuInternal->chooseHalf)
            {
                PlaySE(SE_SELECT);
                MoveCursorToConfirm();
            }
            break;
        }
    }
}

static s8 *GetCurrentPartySlotPtr(void)
{
    if (gPartyMenu.action == PARTY_ACTION_SWITCH || gPartyMenu.action == PARTY_ACTION_SOFTBOILED)
        return &gPartyMenu.slotId2;
    else
        return &gPartyMenu.slotId;
}

static void Task_HandleBerryGiveAnimation(u8 taskId)
{
    u8 berryIndex = gTasks[taskId].data[1];

    if (berryIndex < PARTY_PC_SLOT_COUNT
        && !IsPartyMenuSwitchSpriteAnimDone(sBerryItemSpriteIds[berryIndex]))
        return;

    sBerryGiveFromSlot = -1;
    if (sBerryCount > 0)
    {
        DestroyBerrySlotSprites();
        CreateBerrySlotSprites();
    }
    else
    {
        HandleEmptyBerryDisplay(taskId);
    }
    gTasks[taskId].func = Task_AfterBerryGiveNotice;
}

static void HandleChooseMonSelection(u8 taskId, s8 *slotPtr)
{
    if (*slotPtr == PARTY_SIZE)
    {
        gPartyMenu.task(taskId);
    }
    else if (sBerryGiving)
    {
        if (*slotPtr < PARTY_SIZE
            && GetMonData(&gPlayerParty[*slotPtr], MON_DATA_HELD_ITEM) == ITEM_NONE
            && !GetMonData(&gPlayerParty[*slotPtr], MON_DATA_IS_EGG))
        {
            PlaySE(SE_SELECT);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
            u16 berryItemId = gPartyMenu.bagItem;
            RemoveBagItem(berryItemId, 1);
            SetMonData(&gPlayerParty[*slotPtr], MON_DATA_HELD_ITEM, &berryItemId);
            UpdatePartyMonHeldItemSprite(&gPlayerParty[*slotPtr], &sPartyMenuBoxes[*slotPtr]);
            sBerryGiving = FALSE;
            gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
            DisplayGaveBerriesNotice(berryItemId, 1);
            CollectPartyBerries();
            if (CheckBagHasItem(berryItemId, 1))
            {
                DestroyBerrySlotSprites();
                if (sBerryCount > 0)
                    CreateBerrySlotSprites();
                gTasks[taskId].func = Task_AfterBerryGiveNotice;
            }
            else if (sBerryGiveFromSlot >= 0 && sBerryGiveFromSlot < PARTY_PC_SLOT_COUNT
                && sBerryItemSpriteIds[sBerryGiveFromSlot] != SPRITE_NONE)
            {
                StartPartyMenuSwitchSpriteShrink(sBerryItemSpriteIds[sBerryGiveFromSlot]);
                gTasks[taskId].data[0] = 0;
                gTasks[taskId].data[1] = sBerryGiveFromSlot;
                gTasks[taskId].func = Task_HandleBerryGiveAnimation;
            }
            else
            {
                DestroyBerrySlotSprites();
                if (sBerryCount > 0)
                    CreateBerrySlotSprites();
                else
                    HandleEmptyBerryDisplay(taskId);
                gTasks[taskId].func = Task_AfterBerryGiveNotice;
            }
        }
        else if (*slotPtr < PARTY_SIZE
            && GetMonData(&gPlayerParty[*slotPtr], MON_DATA_HELD_ITEM) != ITEM_NONE
            && !GetMonData(&gPlayerParty[*slotPtr], MON_DATA_IS_EGG))
        {
            PlaySE(SE_SELECT);
            sBerryGiveTarget = *slotPtr;
            DisplayBerryNotice(sText_SwapTheItems);
            gTasks[taskId].func = Task_BerrySwapYesNo;
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
    }
    else
    {
        switch (gPartyMenu.action)
        {
        case PARTY_ACTION_SOFTBOILED:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                Task_TryUseSoftboiledOnPartyMon(taskId);
            }
            break;
        case PARTY_ACTION_USE_ITEM:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
                    sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;

                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                gItemUseCB(taskId, Task_ClosePartyMenuAfterText);
            }
            break;
        case PARTY_ACTION_MOVE_TUTOR:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryTutorSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_MAILBOX_MAIL:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryGiveMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_ITEM:
        case PARTY_ACTION_GIVE_PC_ITEM:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryGiveItemOrMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_SWITCH:
            PlaySE(SE_SELECT);
            SwitchSelectedMons(taskId);
            break;
        case PARTY_ACTION_CHOOSE_AND_CLOSE:
            PlaySE(SE_SELECT);
            Task_ClosePartyMenu(taskId);
            break;
        case PARTY_ACTION_MINIGAME:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                TryEnterMonForMinigame(taskId, (u8)*slotPtr);
            }
            break;
        case PARTY_ACTION_CHOOSE_FAINTED_MON:
        {
            u8 partyId = GetPartyIdFromBattleSlot((u8)*slotPtr);
            if (GetMonData(&gPlayerParty[*slotPtr], MON_DATA_HP) > 0
                || GetMonData(&gPlayerParty[*slotPtr], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG
                || ((gBattleTypeFlags & BATTLE_TYPE_MULTI) && partyId >= (PARTY_SIZE / 2)))
            {
                // Can't select if egg, alive, or doesn't belong to you
                PlaySE(SE_FAILURE);
            }
            else
            {
                PlaySE(SE_SELECT);
                gSelectedMonPartyId = partyId;
                Task_ClosePartyMenu(taskId);
            }
            break;
        }
        case PARTY_ACTION_SEND_MON_TO_BOX:
        {
            u8 partyId = (u8)*slotPtr;
            if ((gBattleTypeFlags & BATTLE_TYPE_MULTI) && partyId >= (PARTY_SIZE / 2))
            {
                // Can't select if mon doesn't belong to you
                PlaySE(SE_FAILURE);
                DisplayPartyMenuMessage(gText_CannotSendMonToBoxPartner, FALSE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            }
            else if (DoesSelectedMonKnowHM((u8 *)slotPtr))
            {
                PlaySE(SE_FAILURE);
                DisplayPartyMenuMessage(gText_CannotSendMonToBoxHM, FALSE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            }
            else
            {
                PlaySE(SE_SELECT);
                gSelectedMonPartyId = GetPartyIdFromBattleSlot(partyId);
                Task_ClosePartyMenu(taskId);
            }
            break;
        }
        default:
        case PARTY_ACTION_ABILITY_PREVENTS:
        case PARTY_ACTION_SWITCHING:
            PlaySE(SE_SELECT);
            Task_TryCreateSelectionWindow(taskId);
            break;
        }
    }
}

static void HandleChooseMonSelect(u8 taskId, s8 *slotPtr)
{
    if (*slotPtr == PARTY_SIZE || *slotPtr == PARTY_SIZE + 1 || IsPcSlot(*slotPtr))
        return;
    if (IsSelectedMonNotEgg((u8 *)slotPtr))
    {
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
            sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;
        else if (gPartyMenu.action == PARTY_ACTION_CHOOSE_MON)
            sReturnToPartyMenuAfterEvo = TRUE;

        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        gItemUseCB(taskId, (gPartyMenu.action == PARTY_ACTION_USE_ITEM) ? Task_ClosePartyMenuAfterText : Task_ReturnToChooseMonAfterText);
    }
}

static bool8 IsSelectedMonNotEgg(u8 *slotPtr)
{
    if (IsPcSlot(*slotPtr))
    {
        u8 boxPos = GetPcSlotBoxPosition(*slotPtr);
        if (boxPos != 0xFF && GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], MON_DATA_IS_EGG))
        {
            PlaySE(SE_FAILURE);
            return FALSE;
        }
        return TRUE;
    }
    if (GetMonData(&gPlayerParty[*slotPtr], MON_DATA_IS_EGG) == TRUE)
    {
        PlaySE(SE_FAILURE);
        return FALSE;
    }
    return TRUE;
}

static bool8 DoesSelectedMonKnowHM(u8 *slotPtr)
{
    if (IsPcSlot(*slotPtr))
        return FALSE;
    if (B_CATCH_SWAP_CHECK_HMS == FALSE)
        return FALSE;

    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (IsMoveHM(GetMonData(&gPlayerParty[*slotPtr], MON_DATA_MOVE1 + i)))
            return TRUE;
    }
    return FALSE;
}

static void HandleChooseMonCancel(u8 taskId, s8 *slotPtr)
{
    switch (gPartyMenu.action)
    {
    case PARTY_ACTION_SEND_OUT:
    case PARTY_ACTION_CHOOSE_FAINTED_MON:
        PlaySE(SE_FAILURE);
        break;
    case PARTY_ACTION_SWITCH:
    case PARTY_ACTION_SOFTBOILED:
        PlaySE(SE_SELECT);
        FinishTwoMonAction(taskId);
        break;
    case PARTY_ACTION_MINIGAME:
        PlaySE(SE_SELECT);
        CancelParticipationPrompt(taskId);
        break;
    case PARTY_ACTION_SEND_MON_TO_BOX:
        PlaySE(SE_SELECT);
        gSelectedMonPartyId = PARTY_SIZE + 1;
        Task_ClosePartyMenu(taskId);
        break;
    default:
        PlaySE(SE_SELECT);
        if (DisplayCancelChooseMonYesNo(taskId) != TRUE)
        {
            if (!MenuHelpers_IsLinkActive())
                gSpecialVar_0x8004 = PARTY_SIZE + 1;
            gPartyMenuUseExitCallback = FALSE;
            *slotPtr = PARTY_SIZE + 1;
            Task_ClosePartyMenu(taskId);
        }
        break;
    }
}

static bool8 DisplayCancelChooseMonYesNo(u8 taskId)
{
    const u8 *stringPtr = NULL;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_CONTEST)
        stringPtr = gText_CancelParticipation;
    else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
        stringPtr = GetFacilityCancelString();

    if (stringPtr == NULL)
        return FALSE;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    StringExpandPlaceholders(gStringVar4, stringPtr);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_CancelChooseMonYesNo;
    return TRUE;
}

static void Task_CancelChooseMonYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleCancelChooseMonYesNoInput;
    }
}

static void Task_HandleCancelChooseMonYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        gPartyMenuUseExitCallback = FALSE;
        gPartyMenu.slotId = PARTY_SIZE + 1;
        ClearSelectedPartyOrder();
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static u16 PartyMenuButtonHandler(s8 *slotPtr)
{
    s8 movementDir;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        movementDir = MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        movementDir = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        movementDir = MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        movementDir = MENU_DIR_RIGHT;
        break;
    default:
        switch (GetLRKeysPressedAndHeld())
        {
        case MENU_L_PRESSED:
            movementDir = MENU_DIR_UP;
            break;
        case MENU_R_PRESSED:
            movementDir = MENU_DIR_DOWN;
            break;
        default:
            movementDir = 0;
            break;
        }
        break;
    }

    if (JOY_NEW(START_BUTTON))
        return START_BUTTON;

    if (movementDir && GetPartyMenuPartyCount() != 0)
    {
        UpdateCurrentPartySelection(slotPtr, movementDir);
        return 0;
    }

    // Pressed Cancel
    if (JOY_NEW(A_BUTTON) && *slotPtr == PARTY_SIZE + 1)
        return B_BUTTON;

    return JOY_NEW(A_BUTTON | B_BUTTON);
}

static void UpdateCurrentPartySelection(s8 *slotPtr, s8 movementDir)
{
    s8 newSlotId = *slotPtr;
    u8 layout = gPartyMenu.layout;

    if (layout == PARTY_LAYOUT_SINGLE)
        UpdatePartySelectionSingleLayout(slotPtr, movementDir);
    else if (layout == PARTY_LAYOUT_SINGLE_PC)
        UpdatePartySelectionSinglePcLayout(slotPtr, movementDir);
    else
        UpdatePartySelectionDoubleLayout(slotPtr, movementDir);

    if (*slotPtr != newSlotId)
    {
        PlaySE(SE_SELECT);
        AnimatePartySlot(newSlotId, 0);
        AnimatePartySlot(*slotPtr, 1);
    }
}

static void UpdatePartySelectionSingleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
        {
            *slotPtr = PARTY_SIZE + 1;
        }
        else if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = GetPartyMenuPartyCount() - 1;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            if (sPartyMenuInternal->chooseHalf)
                *slotPtr = PARTY_SIZE;
            else
                *slotPtr = GetPartyMenuPartyCount() - 1;
        }
        else
        {
            (*slotPtr)--;
        }
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE + 1)
        {
            *slotPtr = 0;
        }
        else
        {
            if (*slotPtr == GetPartyMenuPartyCount() - 1)
            {
                if (sPartyMenuInternal->chooseHalf)
                    *slotPtr = PARTY_SIZE;
                else
                    *slotPtr = PARTY_SIZE + 1;
            }
            else
            {
                (*slotPtr)++;
            }
        }
        break;
    case MENU_DIR_RIGHT:
        if (GetPartyMenuPartyCount() != 1 && *slotPtr == 0)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 0)
                *slotPtr = 1;
            else
                *slotPtr = sPartyMenuInternal->lastSelectedSlot;
        }
        break;
    case MENU_DIR_LEFT:
        if (*slotPtr != 0 && *slotPtr != PARTY_SIZE && *slotPtr != PARTY_SIZE + 1)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 0;
        }
        break;
    }
}

// Returns the PC slot to move to from `slotId` in `movementDir`, or -1 to stay.
// Empty PC slots are skipped; the top row's UP always returns to the lead party
// mon (slot 0), and RIGHT from the rightmost selectable slot of a row goes to
// the neighboring right-column party mons (slots 4 and 5). When a row is not
// full, the rightmost selectable slot is the last PC mon in that row rather
// than column 2.
static s8 GetPcSlotGridTarget(s8 slotId, s8 movementDir)
{
    s8 idx = slotId - PARTY_PC_SLOT_START;

    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (idx >= 3)
        {
            if (IsPcSlotSelectable(PARTY_PC_SLOT_START + idx - 3))
            {
                sLastPartySlotBeforePc = 0;
                return PARTY_PC_SLOT_START + idx - 3;
            }
        }
        sLastPcSlot = slotId;
        sLastPartySlotBeforePc = 0;
        return 0; // lead party mon
    case MENU_DIR_DOWN:
        if (idx < 3)
        {
            if (IsPcSlotSelectable(PARTY_PC_SLOT_START + idx + 3))
            {
                sLastPartySlotBeforePc = 0;
                return PARTY_PC_SLOT_START + idx + 3;
            }
        }
        return -1;
    case MENU_DIR_LEFT:
        if (idx % 3 != 0)
        {
            if (IsPcSlotSelectable(PARTY_PC_SLOT_START + idx - 1))
                return PARTY_PC_SLOT_START + idx - 1;
        }
        return -1;
    case MENU_DIR_RIGHT:
        if (idx % 3 != 2 && IsPcSlotSelectable(PARTY_PC_SLOT_START + idx + 1))
            return PARTY_PC_SLOT_START + idx + 1;
        // No selectable slot to the right, so this is the rightmost PC mon of
        // its row: head to the matching right-column party mon.
        if (sLastPartySlotBeforePc >= 4 && sLastPartySlotBeforePc <= 5
            && GetPartyMenuPartyCount() > sLastPartySlotBeforePc
            && ((idx < 3 && sLastPartySlotBeforePc == 5)
             || (idx >= 3 && sLastPartySlotBeforePc == 4)))
        {
            s8 target = sLastPartySlotBeforePc;
            sLastPartySlotBeforePc = 0;
            return target;
        }
        sLastPartySlotBeforePc = 0;
        if (idx < 3 && GetPartyMenuPartyCount() > 4)
            return 4; // top row to the 5th party mon
        if (idx >= 3 && GetPartyMenuPartyCount() > 5)
            return 5; // bottom row to the 6th party mon
        return -1;
    }
    return -1;
}

static void UpdatePartySelectionSinglePcLayout(s8 *slotPtr, s8 movementDir)
{
    s8 pcSlot;

    if (IsPcSlot(*slotPtr))
    {
        pcSlot = GetPcSlotGridTarget(*slotPtr, movementDir);
        if (pcSlot >= 0)
            *slotPtr = pcSlot;
        return;
    }

    // DOWN from the lead party mon enters the PC box grid
    if (movementDir == MENU_DIR_DOWN && *slotPtr == 0 && !sPartyMenuInternal->chooseHalf)
    {
        if (sLastPcSlot != 0 && IsPcSlotSelectable(sLastPcSlot))
        {
            sLastPartySlotBeforePc = *slotPtr;
            *slotPtr = sLastPcSlot;
            return;
        }
        pcSlot = GetFirstSelectablePcSlot();
        if (pcSlot >= 0)
        {
            sLastPartySlotBeforePc = *slotPtr;
            *slotPtr = pcSlot;
            return;
        }
    }

    // LEFT from the right-column party mons returns to the rightmost PC mon of the matching row
    if (movementDir == MENU_DIR_LEFT && *slotPtr >= 4 && *slotPtr <= 5)
    {
        pcSlot = GetRightmostSelectablePcSlot(*slotPtr - 4);
        if (pcSlot < 0 && *slotPtr == 5)
        {
            pcSlot = GetRightmostSelectablePcSlot(0);
        }
        if (pcSlot >= 0)
        {
            sLastPartySlotBeforePc = *slotPtr;
            *slotPtr = pcSlot;
            return;
        }
        if (GetFirstSelectablePcSlot() < 0)
        {
            UpdatePartySelectionSingleLayout(slotPtr, movementDir);
            return;
        }
        return;
    }

    UpdatePartySelectionSingleLayout(slotPtr, movementDir);
}

static void UpdatePartySelectionDoubleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    // newSlot is used temporarily as a movement direction during its later assignment
    s8 newSlot = movementDir;

    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
        {
            *slotPtr = PARTY_SIZE + 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = GetPartyMenuPartyCount() - 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            if (sPartyMenuInternal->chooseHalf)
            {
                *slotPtr = PARTY_SIZE;
                break;
            }
            (*slotPtr)--;
        }
        newSlot = GetNewSlotDoubleLayout(*slotPtr, newSlot);
        if (newSlot != -1)
            *slotPtr = newSlot;
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = PARTY_SIZE + 1;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            *slotPtr = 0;
        }
        else
        {
            newSlot = GetNewSlotDoubleLayout(*slotPtr, MENU_DIR_DOWN);
            if (newSlot == -1)
            {
                if (sPartyMenuInternal->chooseHalf)
                    *slotPtr = PARTY_SIZE;
                else
                    *slotPtr = PARTY_SIZE + 1;
            }
            else
            {
                *slotPtr = newSlot;
            }
        }
        break;
    case MENU_DIR_RIGHT:
        if (*slotPtr == 0)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 3)
            {
                if (GetMonData(&GetPartyMenuParty()[3], MON_DATA_SPECIES) != SPECIES_NONE)
                    *slotPtr = 3;
            }
            else if (GetMonData(&GetPartyMenuParty()[2], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                *slotPtr = 2;
            }
        }
        else if (*slotPtr == 1)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 5)
            {
                if (GetMonData(&GetPartyMenuParty()[5], MON_DATA_SPECIES) != SPECIES_NONE)
                    *slotPtr = 5;
            }
            else if (GetMonData(&GetPartyMenuParty()[4], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                *slotPtr = 4;
            }
        }
        break;
    case MENU_DIR_LEFT:
        if (*slotPtr == 2 || *slotPtr == 3)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 0;
        }
        else if (*slotPtr == 4 || *slotPtr == 5)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 1;
        }
        break;
    }
}

static s8 GetNewSlotDoubleLayout(s8 slotId, s8 movementDir)
{
    while (TRUE)
    {
        slotId += movementDir;
        if ((u8)slotId >= PARTY_SIZE)
            return -1;
        if (GetMonData(&GetPartyMenuParty()[slotId], MON_DATA_SPECIES) != SPECIES_NONE)
            return slotId;
    }
}

u8 *GetMonNickname(struct Pokemon *mon, u8 *dest)
{
    GetMonData(mon, MON_DATA_NICKNAME, dest);
    return StringGet_Nickname(dest);
}

#define tKeepOpen  data[0]

u8 DisplayPartyMenuMessage(const u8 *str, bool8 keepOpen)
{
    u8 taskId;

    PrintMessage(str);
    taskId = CreateTask(Task_PrintAndWaitForText, 1);
    gTasks[taskId].tKeepOpen = keepOpen;
    return taskId;
}

static void Task_PrintAndWaitForText(u8 taskId)
{
    if (RunTextPrintersRetIsActive(WIN_MSG) != TRUE)
    {
        if (gTasks[taskId].tKeepOpen == FALSE)
        {
            ClearStdWindowAndFrameToTransparent(WIN_MSG, FALSE);
            ClearWindowTilemap(WIN_MSG);
        }
        DestroyTask(taskId);
    }
}

#undef tKeepOpen

bool8 IsPartyMenuTextPrinterActive(void)
{
    return FuncIsActiveTask(Task_PrintAndWaitForText);
}

static void Task_WaitForLinkAndReturnToChooseMon(u8 taskId)
{
    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_ReturnToChooseMonAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        ClearStdWindowAndFrameToTransparent(WIN_MSG, FALSE);
        ClearWindowTilemap(WIN_MSG);
        // If we got here from a field move (e.g. Milk Drink), do the
        // minimal cleanup to return the player to the overworld.
        if (gIsFromFieldMove)
        {
            u8 i;
            gIsFromFieldMove = FALSE;
            gPartyMenu.action = 0;
            for (i = 0; i < PARTY_SIZE; i++)
            {
                AnimatePartySlot(i, (i == gPartyMenu.slotId));
            }
            ClearStdWindowAndFrameToTransparent(6, FALSE);
            ClearWindowTilemap(6);
            DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
            return;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
        {
            gTasks[taskId].func = Task_WaitForLinkAndReturnToChooseMon;
        }
        else
        {
            if (gPartyMenu.action == PARTY_ACTION_SEND_MON_TO_BOX)
                DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON_FOR_BOX);
            else
                DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
        }
    }
}

static u8 *GetDisplayName(struct Pokemon *mon, u8 *dest)
{
    GetMonData(mon, MON_DATA_NICKNAME, dest);
    if (dest[0] == EOS)
    {
        const u8 *speciesName = GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES));
        StringCopy(dest, speciesName);
    }
    return StringGet_Nickname(dest);
}

static u8 *GetDisplayNameBox(struct BoxPokemon *boxMon, u8 *dest)
{
    GetBoxMonData(boxMon, MON_DATA_NICKNAME, dest);
    if (dest[0] == EOS)
    {
        const u8 *speciesName = GetSpeciesName(GetBoxMonData(boxMon, MON_DATA_SPECIES));
        StringCopy(dest, speciesName);
    }
    return StringGet_Nickname(dest);
}

static void DisplayGaveHeldItemMessage(struct Pokemon *mon, u16 item, bool8 keepOpen, u8 unused)
{
    GetDisplayName(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayGaveHeldItemMessageBox(struct BoxPokemon *boxMon, u16 item, bool8 keepOpen, u8 unused)
{
    GetDisplayNameBox(boxMon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayAlreadyHoldingItemSwitchMessage(struct Pokemon *mon, u16 item, bool8 keepOpen)
{
    GetMonNickname(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyHoldingItemSwitch);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayAlreadyHoldingItemSwitchMessageBox(struct BoxPokemon *boxMon, u16 item, bool8 keepOpen)
{
    GetDisplayNameBox(boxMon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyHoldingItemSwitch);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplaySwitchedHeldItemMessage(u16 item, u16 item2, bool8 keepOpen)
{
    CopyItemName(item, gStringVar1);
    CopyItemName(item2, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_SwitchedPkmnItem);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void GiveItemToMon(struct Pokemon *mon, u16 item)
{
    u8 itemBytes[2];

    if (ItemIsMail(item) == TRUE)
    {
        if (GiveMailToMonByItemId(mon, item) == MAIL_NONE)
            return;
    }
    itemBytes[0] = item;
    itemBytes[1] = item >> 8;
    SetMonData(mon, MON_DATA_HELD_ITEM, itemBytes);
    TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.slotId);
}

static u8 TryTakeMonItem(struct Pokemon *mon)
{
    u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    if (item == ITEM_NONE)
        return 0;
    if (AddBagItem(item, 1) == FALSE)
        return 1;

    item = ITEM_NONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.slotId);
    return 2;
}

static void BufferBagFullCantTakeItemMessage(u16 itemUnused)
{
    StringExpandPlaceholders(gStringVar4, gText_BagFullCouldNotRemoveItem);
}

#define tHP           data[0]
#define tMaxHP        data[1]
#define tHPIncrement  data[2]
#define tHPToAdd      data[3]
#define tPartyId      data[4]
#define tStartHP      data[5]

static void Task_PartyMenuModifyHP(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tHP += tHPIncrement;
    tHPToAdd--;
    SetMonData(&gPlayerParty[tPartyId], MON_DATA_HP, &tHP);
    DisplayPartyPokemonHPCheck(&gPlayerParty[tPartyId], &sPartyMenuBoxes[tPartyId], 1);
    DisplayPartyPokemonHPBarCheck(&gPlayerParty[tPartyId], &sPartyMenuBoxes[tPartyId]);
    if (tHPToAdd == 0 || tHP == 0 || tHP == tMaxHP)
    {
        // If HP was recovered, buffer the amount recovered
        if (tHP > tStartHP)
            ConvertIntToDecimalStringN(gStringVar2, tHP - tStartHP, STR_CONV_MODE_LEFT_ALIGN, 3);

        SwitchTaskToFollowupFunc(taskId);
    }
}

void PartyMenuModifyHP(u8 taskId, u8 slot, s8 hpIncrement, s16 hpDifference, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    s16 *data = gTasks[taskId].data;

    tHP = GetMonData(mon, MON_DATA_HP);
    tMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    tHPIncrement = hpIncrement;
    tHPToAdd = hpDifference;
    tPartyId = slot;
    tStartHP = tHP;
    SetTaskFuncWithFollowupFunc(taskId, Task_PartyMenuModifyHP, task);
}

// The usage of hp in this function is mostly nonsense
// Because caseId is always passed 0, none of the other cases ever occur
static void ResetHPTaskData(u8 taskId, u8 caseId, u32 hp)
{
    s16 *data = gTasks[taskId].data;

    switch (caseId) // always zero
    {
        case 0:
            tHP = hp;
            tStartHP = hp;
            break;
        case 1:
            tMaxHP = hp;
            break;
        case 2:
            tHPIncrement = hp;
            break;
        case 3:
            tHPToAdd = hp;
            break;
        case 4:
            tPartyId = hp;
            break;
        case 5:
            SetTaskFuncWithFollowupFunc(taskId, Task_PartyMenuModifyHP, (TaskFunc)hp); // >casting hp as a taskfunc
            break;
    }
}

#undef tHP
#undef tMaxHP
#undef tHPIncrement
#undef tHPToAdd
#undef tPartyId
#undef tStartHP

u8 GetAilmentFromStatus(u32 status)
{
    if (status & STATUS1_PSN_ANY)
        return AILMENT_PSN;
    if (status & STATUS1_PARALYSIS)
        return AILMENT_PRZ;
    if (status & STATUS1_SLEEP)
        return AILMENT_SLP;
    if (status & STATUS1_FREEZE)
        return AILMENT_FRZ;
    if (status & STATUS1_BURN)
        return AILMENT_BRN;
    if (status & STATUS1_FROSTBITE)
        return AILMENT_FRB;
    return AILMENT_NONE;
}

u8 GetMonAilment(struct Pokemon *mon)
{
    u8 ailment;

    if (GetMonData(mon, MON_DATA_HP) == 0)
        return AILMENT_FNT;
    ailment = GetAilmentFromStatus(GetMonData(mon, MON_DATA_STATUS));
    if (ailment != AILMENT_NONE)
        return ailment;
    if (CheckPartyPokerus(mon, 0))
        return AILMENT_PKRS;
    return AILMENT_NONE;
}

static void SetPartyMonsAllowedInMinigame(void)
{
    s16 *ptr;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MINIGAME)
    {
        u8 i;

        ptr = &gPartyMenu.data1;
        gPartyMenu.data1 = 0;
        if (gSpecialVar_0x8005 == 0)
        {
            for (i = 0; i < gPlayerPartyCount; i++)
                *ptr += IsMonAllowedInPokemonJump(&gPlayerParty[i]) << i;
        }
        else
        {
            for (i = 0; i < gPlayerPartyCount; i++)
                *ptr += IsMonAllowedInDodrioBerryPicking(&gPlayerParty[i]) << i;
        }
    }
}

static bool16 IsMonAllowedInPokemonJump(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_IS_EGG) != TRUE && IsSpeciesAllowedInPokemonJump(GetMonData(mon, MON_DATA_SPECIES)))
        return TRUE;
    return FALSE;
}


static bool16 IsMonAllowedInDodrioBerryPicking(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_IS_EGG) != TRUE && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_DODRIO)
        return TRUE;
    return FALSE;
}

static bool8 IsMonAllowedInMinigame(u8 slot)
{
    if (!((gPartyMenu.data1 >> slot) & 1))
        return FALSE;
    return TRUE;
}

static void TryEnterMonForMinigame(u8 taskId, u8 slot)
{
    if (IsMonAllowedInMinigame(slot) == TRUE)
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8004 = slot;
        Task_ClosePartyMenu(taskId);
    }
    else
    {
        PlaySE(SE_FAILURE);
        DisplayPartyMenuMessage(gText_PkmnCantParticipate, FALSE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void CancelParticipationPrompt(u8 taskId)
{
    DisplayPartyMenuMessage(gText_CancelParticipation, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_CancelParticipationYesNo;
}

static void Task_CancelParticipationYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleCancelParticipationYesNoInput;
    }
}

static void Task_HandleCancelParticipationYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        gSpecialVar_0x8004 = PARTY_SIZE + 1;
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static u8 CanTeachMove(struct Pokemon *mon, u16 move)
{
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return CANNOT_LEARN_MOVE_IS_EGG;
    else if (!CanLearnTeachableMove(GetMonData(mon, MON_DATA_SPECIES_OR_EGG), move))
        return CANNOT_LEARN_MOVE;
    else if (MonKnowsMove(mon, move) == TRUE)
        return ALREADY_KNOWS_MOVE;
    else
        return CAN_LEARN_MOVE;
}

static void InitPartyMenuWindows(u8 layout)
{
    switch (layout)
    {
    case PARTY_LAYOUT_SINGLE:
        InitWindows(sSinglePartyMenuWindowTemplate);
        break;
    case PARTY_LAYOUT_SINGLE_PC:
        InitWindows(sSinglePcPartyMenuWindowTemplate);
        break;
    case PARTY_LAYOUT_DOUBLE:
        InitWindows(sDoublePartyMenuWindowTemplate);
        break;
    case PARTY_LAYOUT_MULTI:
        InitWindows(sMultiPartyMenuWindowTemplate);
        break;
    default: // PARTY_LAYOUT_MULTI_SHOWCASE
        InitWindows(sShowcaseMultiPartyMenuWindowTemplate);
        break;
    }
    LoadPartyMenuWindows();
}

static void LoadPartyMenuWindows(void)
{
    u32 i;
    DeactivateAllTextPrinters();
    for (i = 0; i < PARTY_SIZE; i++)
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
    LoadUserWindowBorderGfx(0, 0x4F, BG_PLTT_ID(13));
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(14), PLTT_SIZE_4BPP);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
}

static void CreateCancelConfirmWindows(bool8 chooseHalf)
{
    u8 confirmWindowId;
    u8 cancelWindowId;
    u8 offset;
    u8 mainOffset;

    if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
    {
        if (chooseHalf == TRUE)
        {
            confirmWindowId = AddWindow(&sConfirmButtonWindowTemplate);
            FillWindowPixelBuffer(confirmWindowId, PIXEL_FILL(0));
            mainOffset = GetStringCenterAlignXOffset(FONT_SMALL, gMenuText_Confirm, 48);
            AddTextPrinterParameterized4(confirmWindowId, FONT_SMALL, mainOffset, 1, 0, 0, sFontColorTable[0], TEXT_SKIP_DRAW, gMenuText_Confirm);
            PutWindowTilemap(confirmWindowId);
            CopyWindowToVram(confirmWindowId, COPYWIN_GFX);
            cancelWindowId = AddWindow(&sMultiCancelButtonWindowTemplate);
            offset = 0;
        }
        else
        {
            cancelWindowId = AddWindow(&sCancelButtonWindowTemplate);
            offset = 3;
        }
        FillWindowPixelBuffer(cancelWindowId, PIXEL_FILL(0));

        // Branches are functionally identical. Second branch is never reached, Spin Trade wasnt fully implemented
        if (gPartyMenu.menuType != PARTY_MENU_TYPE_SPIN_TRADE)
        {
            mainOffset = GetStringCenterAlignXOffset(FONT_SMALL, gText_Cancel, 48);
            AddTextPrinterParameterized3(cancelWindowId, FONT_SMALL, mainOffset + offset, 1, sFontColorTable[0], TEXT_SKIP_DRAW, gText_Cancel);
        }
        else
        {
            mainOffset = GetStringCenterAlignXOffset(FONT_SMALL, gText_Cancel2, 48);
            AddTextPrinterParameterized3(cancelWindowId, FONT_SMALL, mainOffset + offset, 1, sFontColorTable[0], TEXT_SKIP_DRAW, gText_Cancel2);
        }
        PutWindowTilemap(cancelWindowId);
        CopyWindowToVram(cancelWindowId, COPYWIN_GFX);
        ScheduleBgCopyTilemapToVram(0);
    }
}

static u16 *GetPartyMenuPalBufferPtr(u8 paletteId)
{
    return &sPartyMenuInternal->palBuffer[paletteId];
}

static void BlitBitmapToPartyWindow(u8 windowId, const u8 *b, u8 c, u8 x, u8 y, u8 width, u8 height)
{
    u8 *pixels = AllocZeroed(height * width * 32);
    u8 i, j;

    if (pixels != NULL)
    {
        for (i = 0; i < height; i++)
        {
            for (j = 0; j < width; j++)
                CpuCopy16(GetPartyMenuBgTile(b[x + j + ((y + i) * c)]), &pixels[(i * width + j) * 32], 32);
        }
        BlitBitmapToWindow(windowId, pixels, x * 8, y * 8, width * 8, height * 8);
        Free(pixels);
    }
}

static void BlitBitmapToPartyWindow_LeftColumn(u8 windowId, u8 x, u8 y, u8 width, u8 height, bool8 hideHP)
{
    if (width == 0 && height == 0)
    {
        width = 10;
        height = 7;
    }
    if (hideHP == FALSE)
        BlitBitmapToPartyWindow(windowId, sSlotTilemap_Main, 10, x, y, width, height);
    else
        BlitBitmapToPartyWindow(windowId, sSlotTilemap_MainNoHP, 10, x, y, width, height);
}

static void BlitBitmapToPartyWindow_RightColumn(u8 windowId, u8 x, u8 y, u8 width, u8 height, bool8 hideHP)
{
    if (width == 0 && height == 0)
    {
        width = 18;
        height = 3;
    }
    if (hideHP == FALSE)
        BlitBitmapToPartyWindow(windowId, sSlotTilemap_Wide, 18, x, y, width, height);
    else
        BlitBitmapToPartyWindow(windowId, sSlotTilemap_WideNoHP, 18, x, y, width, height);
}

static void DrawEmptySlot(u8 windowId)
{
    BlitBitmapToPartyWindow(windowId, sSlotTilemap_WideEmpty, 18, 0, 0, 18, 3);
}

#define LOAD_PARTY_BOX_PAL(paletteIds, paletteOffsets)                                                    \
{                                                                                                         \
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[0]), paletteOffsets[0] + palOffset, PLTT_SIZEOF(1));  \
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[1]), paletteOffsets[1] + palOffset, PLTT_SIZEOF(1));  \
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[2]), paletteOffsets[2] + palOffset, PLTT_SIZEOF(1));  \
}

static const u8 sPartyBoxEvolutionPalIds1[] = {57, 58, 58};
static const u8 sPartyBoxEvolutionPalIds2[] = {2, 58, 58};
static const u8 sPartyBoxCurrSelectionEvolutionPalIds[] = {57, 58, 58};
static const u8 sPartyBoxPurplePalIds1[] = {66, 68, 68};
static const u8 sPartyBoxPurplePalIds2[] = {28, 68, 68};
static const u8 sPartyBoxCurrSelectionPurplePalIds1[] = {70, 72, 72};
static const u8 sPartyBoxCurrSelectionPurplePalIds2[] = {8, 72, 72};

// Returns TRUE if the pokemon (by species, either in the party or in the PC box)
// can currently evolve, which turns the party box background light green and the
// PC pokeball top light green. Levels are ignored because every pokemon in Blitz
// is obtained at level 15 or higher, so any level-based gate could only ever
// fail due to GetBoxMonData(MON_DATA_LEVEL) returning 0 for box mons.
static bool8 PartyMonCanEvolve(u16 species, u8 level)
{
    return ((VarGet(VAR_BADGE_COUNT) >= 8 && (
            species == SPECIES_SLIGGOO
         || species == SPECIES_SLIGGOO_HISUI
        )) || (VarGet(VAR_BADGE_COUNT) >= 6 && (
            species == SPECIES_GRAVELER
         || species == SPECIES_KADABRA
         || species == SPECIES_PORYGON2
         || species == SPECIES_MAGMAR
         || species == SPECIES_ELECTABUZZ
         || species == SPECIES_GURDURR
         || species == SPECIES_HAUNTER
         || species == SPECIES_BOLDORE
         || species == SPECIES_MACHOKE
         || species == SPECIES_DUSCLOPS
        )) || (VarGet(VAR_BADGE_COUNT) >= 4 && (
            species == SPECIES_VULPIX_ALOLA
         || species == SPECIES_GROWLITHE
         || species == SPECIES_GROWLITHE_HISUI
         || species == SPECIES_PANSEAR
         || species == SPECIES_CHARCADET
         || species == SPECIES_BINACLE
         //|| species == SPECIES_CAPSAKID
         || species == SPECIES_POLIWHIRL
         || species == SPECIES_SHELLDER
         || species == SPECIES_STARYU
         || species == SPECIES_LOMBRE
         || species == SPECIES_PIKACHU
         || species == SPECIES_EELEKTRIK
         || species == SPECIES_MAGNETON
         || species == SPECIES_CHARJABUG
         || species == SPECIES_GLOOM
         || species == SPECIES_ONIX
         || species == SPECIES_PETILIL
         //|| species == SPECIES_WEEPINBELL
         || species == SPECIES_EXEGGCUTE
         //|| species == SPECIES_NUZLEAF
         || species == SPECIES_EEVEE
         || species == SPECIES_NOSEPASS
         || species == SPECIES_TADBULB
         || species == SPECIES_VOLTORB_HISUI
         //|| species == SPECIES_VULPIX
         || species == SPECIES_CETODDLE
         //|| species == SPECIES_SUNKERN
         || species == SPECIES_COTTONEE
         || species == SPECIES_HELIOPTILE
         || species == SPECIES_CLOBBOPUS
         //|| species == SPECIES_NIDORINA
         //|| species == SPECIES_NIDORINO
         || species == SPECIES_CLEFAIRY
         || species == SPECIES_JIGGLYPUFF
         || species == SPECIES_GLIGAR
         //|| species == SPECIES_MUNNA
         || species == SPECIES_KIRLIA
         || species == SPECIES_SNORUNT
         || species == SPECIES_MURKROW
         || species == SPECIES_MISDREAVUS
         || species == SPECIES_DOUBLADE
         || species == SPECIES_LAMPENT
         || species == SPECIES_SNEASEL
         || species == SPECIES_ROSELIA
         || species == SPECIES_TOGETIC
         || species == SPECIES_MINCCINO
         || GET_BASE_SPECIES_ID(species) == SPECIES_FLOETTE
         || species == SPECIES_SKRELP
         || species == SPECIES_SEADRA
         //|| species == SPECIES_SLOWPOKE
         || species == SPECIES_SLOWPOKE_GALAR
         || species == SPECIES_SCYTHER
         || species == SPECIES_NOIBAT
         || species == SPECIES_FEEBAS
         || species == SPECIES_PILOSWINE
         || species == SPECIES_ELGYEM
         || species == SPECIES_MEDITITE
         || species == SPECIES_SKORUPI
         || species == SPECIES_CROAGUNK
         || species == SPECIES_SNOVER
         || species == SPECIES_LARVESTA
         || species == SPECIES_SCRAGGY
         || species == SPECIES_CLAUNCHER
         || species == SPECIES_TIRTOUGA
         || species == SPECIES_AMAURA
         || species == SPECIES_VAROOM
         || species == SPECIES_GOLETT
         || species == SPECIES_RUFFLET
         || species == SPECIES_FRILLISH
         || species == SPECIES_SANDYGAST
         || species == SPECIES_CORSOLA_GALAR
         || species == SPECIES_PONYTA
         || species == SPECIES_SHUPPET
         || species == SPECIES_TYRUNT
         || species == SPECIES_ARCHEN
         || species == SPECIES_ANORITH
         || species == SPECIES_OMANYTE
         || species == SPECIES_KABUTO
         || species == SPECIES_WAILMER
         //|| species == SPECIES_PONYTA_GALAR
        )) || (VarGet(VAR_BADGE_COUNT) >= 2 && (
            species == SPECIES_LITWICK
         || species == SPECIES_SOLOSIS
         || species == SPECIES_JANGMO_O
         || species == SPECIES_TRAPINCH
         || species == SPECIES_VANILLITE
         || species == SPECIES_HATENNA
         || species == SPECIES_DUSKULL
         || species == SPECIES_SPHEAL
         || species == SPECIES_HORSEA
         || species == SPECIES_ARON
         || species == SPECIES_AXEW
         || species == SPECIES_GOOMY
         || species == SPECIES_KLINK
         || species == SPECIES_GOTHITA
         || species == SPECIES_HONEDGE
         || species == SPECIES_IMPIDIMP
         || species == SPECIES_FRIGIBAX
         //|| species == SPECIES_DEINO
         || species == SPECIES_TYNAMO
         || species == SPECIES_SWINUB
        )) || (VarGet(VAR_BADGE_COUNT) >= 0 && (
            GET_BASE_SPECIES_ID(species) == SPECIES_SCATTERBUG
         || GET_BASE_SPECIES_ID(species) == SPECIES_SPEWPA
         || species == SPECIES_PIKIPEK
         || species == SPECIES_MAREEP
         || species == SPECIES_CYNDAQUIL
         || species == SPECIES_SHINX
         || species == SPECIES_TAROUNTULA
         || species == SPECIES_STARLY
         || species == SPECIES_WEEDLE
         || species == SPECIES_KAKUNA
         || species == SPECIES_LOTAD
         || species == SPECIES_BLIPBUG
         || species == SPECIES_CHIMCHAR
         || species == SPECIES_DODUNO
         || species == SPECIES_PICHU
         || species == SPECIES_CLEFFA
         || species == SPECIES_IGGLYBUFF
         || species == SPECIES_AZURILL
        )) || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_RUSTBORO_CITY_GYM) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_RUSTBORO_CITY_GYM) && (
            species == SPECIES_APPLIN
        )) || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_RUSTBORO_CITY_GYM_VIOLA_EDITION) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_RUSTBORO_CITY_GYM_VIOLA_EDITION) && (
            species == SPECIES_APPLIN
        )) || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_FORTREE_CITY_GYM) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_FORTREE_CITY_GYM) && (
            species == SPECIES_APPLIN
        )) || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LAVARIDGE_TOWN_GYM_1F) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LAVARIDGE_TOWN_GYM_1F) && (
            species == SPECIES_APPLIN
        )) || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LAVARIDGE_TOWN_GYM_B1F) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LAVARIDGE_TOWN_GYM_B1F) && (
            species == SPECIES_APPLIN
        )));
}

static void LoadPartyBoxPalette(struct PartyMenuBox *menuBox, u8 palFlags)
{
    u8 palOffset = BG_PLTT_ID(GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM));

    if (palFlags & PARTY_PAL_NO_MON)
    {
        LOAD_PARTY_BOX_PAL(sPartyBoxNoMonPalIds, sPartyBoxNoMonPalOffsets);
    }
    else if (palFlags & PARTY_PAL_TO_SOFTBOIL)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2);
        }
        else
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2);
        }
    }
    else if (palFlags & PARTY_PAL_SWITCHING)
    {
        LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1);
        LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2);
    }
    else if (palFlags & PARTY_PAL_TO_SWITCH)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2);
        }
        else
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2);
        }
    }
    else if (palFlags & PARTY_PAL_FAINTED)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionFaintedPalIds, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2);
        }
        else
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxFaintedPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxFaintedPalIds2, sPartyBoxPalOffsets2);
        }
    }
    else if (palFlags & PARTY_PAL_MULTI_ALT)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionMultiPalIds, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2);
        }
        else
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxMultiPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxMultiPalIds2, sPartyBoxPalOffsets2);
        }
    }
    else if (palFlags & PARTY_PAL_SELECTED)
    {
        LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds1, sPartyBoxPalOffsets1);
        LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2);
    }
    else
    {
        LOAD_PARTY_BOX_PAL(sPartyBoxEmptySlotPalIds1, sPartyBoxPalOffsets1);
        LOAD_PARTY_BOX_PAL(sPartyBoxEmptySlotPalIds2, sPartyBoxPalOffsets2);
    }

//    if (!(palFlags & (PARTY_PAL_NO_MON | PARTY_PAL_FAINTED | PARTY_PAL_MULTI_ALT))
//        && ((VarGet(VAR_BADGE_COUNT) < 2 && (
//            GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_ABSOL
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_VIGOROTH
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_APPLETUN
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_DIPPLIN
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_FLAPPLE
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_FALINKS
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_HAWLUCHA
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_KLAWF
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_MILTANK
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_TURTONATOR
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_STONJOURNER
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_STANTLER
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_BOMBIRDIER
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_ROTOM
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_SCYTHER
//         || GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES) == SPECIES_SNEASEL
//         || GET_BASE_SPECIES_ID(GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES)) == SPECIES_MINIOR
//        ))))
//    {
//        if (palFlags & PARTY_PAL_SELECTED)
//        {
//            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPurplePalIds1, sPartyBoxPalOffsets1);
//            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionPurplePalIds2, sPartyBoxPalOffsets2);
//        }
//        else
//        {
//            LOAD_PARTY_BOX_PAL(sPartyBoxPurplePalIds1, sPartyBoxPalOffsets1);
//            LOAD_PARTY_BOX_PAL(sPartyBoxPurplePalIds2, sPartyBoxPalOffsets2);
//        }}
    if (!(palFlags & (PARTY_PAL_NO_MON | PARTY_PAL_FAINTED | PARTY_PAL_MULTI_ALT))
        && PartyMonCanEvolve(GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_SPECIES), GetMonData(&gPlayerParty[menuBox->windowId], MON_DATA_LEVEL)))
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxCurrSelectionEvolutionPalIds, sPartyBoxPalOffsets1);
        }
        else
        {
            LOAD_PARTY_BOX_PAL(sPartyBoxEvolutionPalIds1, sPartyBoxPalOffsets1);
            LOAD_PARTY_BOX_PAL(sPartyBoxEvolutionPalIds2, sPartyBoxPalOffsets2);
        }
    }
}

static void DisplayPartyPokemonBarDetail(u8 windowId, const u8 *str, u8 color, const u8 *align)
{
    AddTextPrinterParameterized3(windowId, FONT_SMALL, align[0], align[1], sFontColorTable[color], 0, str);
}

static void DisplayPartyPokemonBarDetailToFit(u8 windowId, const u8 *str, u8 color, const u8 *align, u32 width)
{
    AddTextPrinterParameterized3(windowId, GetFontIdToFit(str, FONT_SMALL, 0, width), align[0], align[1], sFontColorTable[color], 0, str);
}

static void DisplayPartyPokemonNickname(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 c)
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        if (c == 1)
            menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[0] >> 3, menuBox->infoRects->dimensions[1] >> 3, menuBox->infoRects->dimensions[2] >> 3, menuBox->infoRects->dimensions[3] >> 3, FALSE);
        GetMonNickname(mon, nickname);
        DisplayPartyPokemonBarDetailToFit(menuBox->windowId, nickname, 0, menuBox->infoRects->dimensions, 50);
    }
}

static void DisplayPartyPokemonLevelCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        u8 ailment = GetMonAilment(mon);
        if (ailment == AILMENT_NONE || ailment == AILMENT_PKRS)
        {
            if (c != 0)
                menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[4] >> 3, (menuBox->infoRects->dimensions[5] >> 3) + 1, menuBox->infoRects->dimensions[6] >> 3, menuBox->infoRects->dimensions[7] >> 3, FALSE);
            if (c != 2)
                DisplayPartyPokemonLevel(GetMonData(mon, MON_DATA_LEVEL), menuBox);
        }
    }
}

static void DisplayPartyPokemonLevel(u8 level, struct PartyMenuBox *menuBox)
{
    ConvertIntToDecimalStringN(gStringVar2, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(gStringVar1, gText_LevelSymbol);
    StringAppend(gStringVar1, gStringVar2);
    DisplayPartyPokemonBarDetail(menuBox->windowId, gStringVar1, 0, &menuBox->infoRects->dimensions[4]);
}

static void DisplayPartyPokemonGenderNidoranCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 c)
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    if (c == 1)
        menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[8] >> 3, (menuBox->infoRects->dimensions[9] >> 3) + 1, menuBox->infoRects->dimensions[10] >> 3, menuBox->infoRects->dimensions[11] >> 3, FALSE);
    GetMonNickname(mon, nickname);
    DisplayPartyPokemonGender(GetMonGender(mon), GetMonData(mon, MON_DATA_SPECIES), nickname, menuBox);
}

static void DisplayPartyPokemonGender(u8 gender, u16 species, u8 *nickname, struct PartyMenuBox *menuBox)
{
    u8 palOffset = BG_PLTT_ID(GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM));

    if (species == SPECIES_NONE)
        return;
    if ((species == SPECIES_NIDORAN_M || species == SPECIES_NIDORAN_F) && StringCompare(nickname, GetSpeciesName(species)) == 0)
        return;
    switch (gender)
    {
    case MON_MALE:
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderMalePalIds[0]), sGenderPalOffsets[0] + palOffset, PLTT_SIZEOF(1));
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderMalePalIds[1]), sGenderPalOffsets[1] + palOffset, PLTT_SIZEOF(1));
        DisplayPartyPokemonBarDetail(menuBox->windowId, gText_MaleSymbol, 2, &menuBox->infoRects->dimensions[8]);
        break;
    case MON_FEMALE:
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderFemalePalIds[0]), sGenderPalOffsets[0] + palOffset, PLTT_SIZEOF(1));
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderFemalePalIds[1]), sGenderPalOffsets[1] + palOffset, PLTT_SIZEOF(1));
        DisplayPartyPokemonBarDetail(menuBox->windowId, gText_FemaleSymbol, 2, &menuBox->infoRects->dimensions[8]);
        break;
    }
}

static void DisplayPartyPokemonHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        if (c != 0)
            menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[12] >> 3, (menuBox->infoRects->dimensions[13] >> 3) + 1, menuBox->infoRects->dimensions[14] >> 3, menuBox->infoRects->dimensions[15] >> 3, FALSE);
        if (c != 2)
            DisplayPartyPokemonHP(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP), menuBox);
    }
}

static void DisplayParty4DigitsHP(struct PartyMenuBox *menuBox, const u8 *str, const u8 *origAlings, u32 toSub)
{
    u8 newAligns[4];

    memcpy(newAligns, origAlings, sizeof(newAligns));
    newAligns[0] -= toSub; // x, so that the hp fits
    DisplayPartyPokemonBarDetail(menuBox->windowId, str, 0, newAligns);
}

static void DisplayPartyPokemonHP(u16 hp, u16 maxhp, struct PartyMenuBox *menuBox)
{
    bool32 fourDigits = (maxhp >= 1000);
    u8 *strOut = ConvertIntToDecimalStringN(gStringVar1, hp, STR_CONV_MODE_RIGHT_ALIGN, fourDigits ? 4 : 3);

    strOut[0] = CHAR_SLASH;
    strOut[1] = EOS;

    if (fourDigits)
        DisplayParty4DigitsHP(menuBox, gStringVar1, &menuBox->infoRects->dimensions[12], 10);
    else
        DisplayPartyPokemonBarDetail(menuBox->windowId, gStringVar1, 0, &menuBox->infoRects->dimensions[12]);
}

static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        if (c != 0)
            menuBox->infoRects->blitFunc(menuBox->windowId, (menuBox->infoRects->dimensions[16] >> 3) + 1, (menuBox->infoRects->dimensions[17] >> 3) + 1, menuBox->infoRects->dimensions[18] >> 3, menuBox->infoRects->dimensions[19] >> 3, FALSE);
        if (c != 2)
            DisplayPartyPokemonMaxHP(GetMonData(mon, MON_DATA_MAX_HP), menuBox);
    }
}

static void DisplayPartyPokemonMaxHP(u16 maxhp, struct PartyMenuBox *menuBox)
{
    bool32 fourDigits = (maxhp >= 1000);

    ConvertIntToDecimalStringN(gStringVar2, maxhp, STR_CONV_MODE_RIGHT_ALIGN, fourDigits ? 4 : 3);
    StringCopy(gStringVar1, gText_Slash);
    StringAppend(gStringVar1, gStringVar2);

    if (fourDigits)
        DisplayParty4DigitsHP(menuBox, gStringVar1, &menuBox->infoRects->dimensions[16], 5);
    else
        DisplayPartyPokemonBarDetail(menuBox->windowId, gStringVar1, 0, &menuBox->infoRects->dimensions[16]);
}

static void DisplayPartyPokemonHPBarCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
        DisplayPartyPokemonHPBar(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP), menuBox);
}

static void DisplayPartyPokemonHPBar(u16 hp, u16 maxhp, struct PartyMenuBox *menuBox)
{
    u8 palOffset = BG_PLTT_ID(GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM));
    u8 hpFraction;

    switch (GetHPBarLevel(hp, maxhp))
    {
    case HP_BAR_GREEN:
    case HP_BAR_FULL:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarGreenPalIds[0]), sHPBarPalOffsets[0] + palOffset, PLTT_SIZEOF(1));
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarGreenPalIds[1]), sHPBarPalOffsets[1] + palOffset, PLTT_SIZEOF(1));
        break;
    case HP_BAR_YELLOW:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarYellowPalIds[0]), sHPBarPalOffsets[0] + palOffset, PLTT_SIZEOF(1));
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarYellowPalIds[1]), sHPBarPalOffsets[1] + palOffset, PLTT_SIZEOF(1));
        break;
    default:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarRedPalIds[0]), sHPBarPalOffsets[0] + palOffset, PLTT_SIZEOF(1));
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarRedPalIds[1]), sHPBarPalOffsets[1] + palOffset, PLTT_SIZEOF(1));
        break;
    }

    hpFraction = GetScaledHPFraction(hp, maxhp, menuBox->infoRects->dimensions[22]);
    FillWindowPixelRect(menuBox->windowId, sHPBarPalOffsets[1], menuBox->infoRects->dimensions[20], menuBox->infoRects->dimensions[21], hpFraction, 1);
    FillWindowPixelRect(menuBox->windowId, sHPBarPalOffsets[0], menuBox->infoRects->dimensions[20], menuBox->infoRects->dimensions[21] + 1, hpFraction, 2);
    if (hpFraction != menuBox->infoRects->dimensions[22])
    {
        // This appears to be an alternating fill
        FillWindowPixelRect(menuBox->windowId, 0x0D, menuBox->infoRects->dimensions[20] + hpFraction, menuBox->infoRects->dimensions[21], menuBox->infoRects->dimensions[22] - hpFraction, 1);
        FillWindowPixelRect(menuBox->windowId, 0x02, menuBox->infoRects->dimensions[20] + hpFraction, menuBox->infoRects->dimensions[21] + 1, menuBox->infoRects->dimensions[22] - hpFraction, 2);
    }
    CopyWindowToVram(menuBox->windowId, COPYWIN_GFX);
}

static void DisplayPartyPokemonDescriptionText(u8 stringID, struct PartyMenuBox *menuBox, u8 c)
{
    if (c)
    {
        int width = ((menuBox->infoRects->descTextLeft % 8) + menuBox->infoRects->descTextWidth + 7) / 8;
        int height = ((menuBox->infoRects->descTextTop % 8) + menuBox->infoRects->descTextHeight + 7) / 8;
        menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->descTextLeft >> 3, menuBox->infoRects->descTextTop >> 3, width, height, TRUE);
    }
    if (c != 2)
        AddTextPrinterParameterized3(menuBox->windowId, FONT_NORMAL, menuBox->infoRects->descTextLeft, menuBox->infoRects->descTextTop, sFontColorTable[0], 0, sDescriptionStringTable[stringID]);
}

static void PartyMenuRemoveWindow(u8 *ptr)
{
    if (*ptr != WINDOW_NONE)
    {
        ClearStdWindowAndFrameToTransparent(*ptr, FALSE);
        RemoveWindow(*ptr);
        *ptr = WINDOW_NONE;
        ScheduleBgCopyTilemapToVram(2);
    }
}

static const u8 *const sSketchActionStringTable[] = {gText_SketchWhichMove};

void DisplayPartyMenuStdMessage(u32 stringId)
{
    u8 *windowPtr = &sPartyMenuInternal->windowId[1];

    if (*windowPtr != WINDOW_NONE)
        PartyMenuRemoveWindow(windowPtr);

    if (stringId != PARTY_MSG_NONE)
    {
        switch (stringId)
        {
        case PARTY_MSG_DO_WHAT_WITH_MON:
        case PARTY_MSG_GIVE_TO_WHICH_MON:
            *windowPtr = AddWindow(&sDoWhatWithMonMsgWindowTemplate);
            break;
        case PARTY_MSG_DO_WHAT_WITH_ITEM:
            *windowPtr = AddWindow(&sDoWhatWithItemMsgWindowTemplate);
            break;
        case PARTY_MSG_DO_WHAT_WITH_MAIL:
            *windowPtr = AddWindow(&sDoWhatWithMailMsgWindowTemplate);
            break;
        case PARTY_MSG_RESTORE_WHICH_MOVE:
        case PARTY_MSG_BOOST_PP_WHICH_MOVE:
            *windowPtr = AddWindow(&sWhichMoveMsgWindowTemplate);
            break;
        case PARTY_MSG_ALREADY_HOLDING_ONE:
            *windowPtr = AddWindow(&sAlreadyHoldingOneMsgWindowTemplate);
            break;
        case PARTY_MSG_WHICH_APPLIANCE:
            *windowPtr = AddWindow(&sOrderWhichApplianceMsgWindowTemplate);
            break;
        default:
            *windowPtr = AddWindow(&sDefaultPartyMsgWindowTemplate);
            break;
        }

        if (stringId == PARTY_MSG_CHOOSE_MON)
        {
            if (sPartyMenuInternal->chooseHalf)
                stringId = PARTY_MSG_CHOOSE_MON_AND_CONFIRM;
            else if (!ShouldUseChooseMonText())
                stringId = PARTY_MSG_CHOOSE_MON_OR_CANCEL;

            if (gPlayerPartyCount == 0)
                stringId = PARTY_MSG_NO_POKEMON;
        }
        DrawStdFrameWithCustomTileAndPalette(*windowPtr, FALSE, 0x4F, 13);
        StringExpandPlaceholders(gStringVar4, sActionStringTable[stringId]);
        AddTextPrinterParameterized(*windowPtr, FONT_NORMAL, gStringVar4, 0, 1, 0, 0);
        ScheduleBgCopyTilemapToVram(2);
    }
}

static bool8 ShouldUseChooseMonText(void)
{
    struct Pokemon *party = gPlayerParty;
    u8 i;
    u8 numAliveMons = 0;

    if (gPartyMenu.action == PARTY_ACTION_SEND_OUT)
        return TRUE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE && (GetMonData(&party[i], MON_DATA_HP) != 0 || GetMonData(&party[i], MON_DATA_IS_EGG)))
            numAliveMons++;
        if (numAliveMons > 1)
            return TRUE;
    }
    return FALSE;
}

static u8 DisplaySelectionWindow(u8 windowType)
{
    struct WindowTemplate window = {0};
    u8 cursorDimension;
    u8 letterSpacing;
    u8 i;

    switch (windowType)
    {
    case SELECTWINDOW_ACTIONS:
        SetWindowTemplateFields(&window, 2, 19, 19 - (sPartyMenuInternal->numActions * 2), 10, sPartyMenuInternal->numActions * 2, 14, 0x2E9);
        break;
    case SELECTWINDOW_ITEM:
        window = sItemGiveTakeWindowTemplate;
        window.height = sPartyMenuInternal->numActions * 2;
        window.tilemapTop = 19 - window.height;
        break;
    case SELECTWINDOW_MAIL:
        window = sMailReadTakeWindowTemplate;
        break;
    case SELECTWINDOW_CATALOG:
        window = sCatalogSelectWindowTemplate;
        break;
    case SELECTWINDOW_ZYGARDECUBE:
        window = sZygardeCubeSelectWindowTemplate;
        break;
    case SELECTWINDOW_BURMY_BINDER:
        window = sBurmyBinderSelectWindowTemplate;
        break;
    case SELECTWINDOW_MOVES:
        window = sMoveSelectWindowTemplate;
        break;
    }

    sPartyMenuInternal->windowId[0] = AddWindow(&window);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[0], FALSE, 0x4F, 13);
    if (windowType == SELECTWINDOW_MOVES)
        return sPartyMenuInternal->windowId[0];
    cursorDimension = GetMenuCursorDimensionByFont(FONT_NORMAL, 0);
    letterSpacing = GetFontAttribute(FONT_NORMAL, FONTATTR_LETTER_SPACING);

    for (i = 0; i < sPartyMenuInternal->numActions; i++)
    {
        const u8 *text;
        u8 fontColorsId = 3;

        if (sPartyMenuInternal->actions[i] >= MENU_FIELD_MOVES)
            fontColorsId = 4;
        if (sPartyMenuInternal->actions[i] >= MENU_LEVEL_UP_MOVES && sPartyMenuInternal->actions[i] <= MENU_SUB_MOVES)
            fontColorsId = 6;

        if (sPartyMenuInternal->actions[i] >= MENU_FIELD_MOVES)
            text = GetMoveName(FieldMove_GetMoveId(sPartyMenuInternal->actions[i] - MENU_FIELD_MOVES));
        else if (sPartyMenuInternal->actions[i] == MENU_CLEAR)
            text = sText_Clear;
        else if (sPartyMenuInternal->actions[i] == MENU_CATALOG_PLANT)
            text = sText_PlantCloak;
        else if (sPartyMenuInternal->actions[i] == MENU_CATALOG_SANDY)
            text = sText_SandyCloak;
        else if (sPartyMenuInternal->actions[i] == MENU_CATALOG_TRASH)
            text = sText_TrashCloak;
        else
            text = sCursorOptions[sPartyMenuInternal->actions[i]].text;

        AddTextPrinterParameterized4(sPartyMenuInternal->windowId[0], FONT_NORMAL, cursorDimension, (i * 16) + 1, letterSpacing, 0, sFontColorTable[fontColorsId], 0, text);
    }

    InitMenuInUpperLeftCorner(sPartyMenuInternal->windowId[0], sPartyMenuInternal->numActions, 0, TRUE);
    ScheduleBgCopyTilemapToVram(2);

    return sPartyMenuInternal->windowId[0];
}

static void PrintMessage(const u8 *text)
{
    DrawStdFrameWithCustomTileAndPalette(WIN_MSG, FALSE, 0x4F, 13);
    gTextFlags.canABSpeedUpPrint = TRUE;
    AddTextPrinterParameterized2(WIN_MSG, FONT_NORMAL, text, GetPlayerTextSpeedDelay(), 0, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
}

static void PartyMenuDisplayYesNoMenu(void)
{
    CreateYesNoMenu(&sPartyMenuYesNoWindowTemplate, 0x4F, 13, 0);
}

static void SetPartyMonSelectionActions(struct Pokemon *mons, u8 slotId, u8 action)
{
    u8 i;

    if (action == ACTIONS_NONE)
    {
        SetPartyMonFieldSelectionActions(mons, slotId);
    }
    else if (action == ACTIONS_ITEM)
    {
        sPartyMenuInternal->numActions = 0;
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_GIVE);
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_TAKE_ITEM);
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MOVE_ITEM);
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CLEAR);
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
    }
    else if (action == ACTIONS_MOVES_SUB && P_PARTY_MOVE_RELEARNER)
    {
        sPartyMenuInternal->numActions = 0;
        SetPartyMonLearnMoveSelectionActions(mons, slotId);
    }
    else
    {
        sPartyMenuInternal->numActions = sPartyMenuActionCounts[action];
        for (i = 0; i < sPartyMenuInternal->numActions; i++)
            sPartyMenuInternal->actions[i] = sPartyMenuActions[action][i];
    }
}

static bool8 MonNeedsHealing(struct Pokemon *mon)
{
    u32 i;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;

    if (GetMonData(mon, MON_DATA_HP) < GetMonData(mon, MON_DATA_MAX_HP))
        return TRUE;

    if (GetMonData(mon, MON_DATA_STATUS) != STATUS1_NONE)
        return TRUE;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) != MOVE_NONE
            && GetMonData(mon, MON_DATA_PP1 + i) < GetMovePP(GetMonData(mon, MON_DATA_MOVE1 + i)))
            return TRUE;
    }

    return FALSE;
}

// Teleport is a one-time field move per evolutionary line. The saved flag is
// shared by every member of a line, so evolving after use does not refresh it.
static bool8 TryGetTeleportUsageFlag(u16 species, u16 *flag)
{
    switch (species)
    {
    case SPECIES_ABRA:
    case SPECIES_KADABRA:
    case SPECIES_ALAKAZAM:
        *flag = FLAG_ABRA_USED_TELEPORT;
        return TRUE;
    case SPECIES_RALTS:
    case SPECIES_KIRLIA:
    case SPECIES_GARDEVOIR:
    case SPECIES_GALLADE:
        *flag = FLAG_RALTS_USED_TELEPORT;
        return TRUE;
    case SPECIES_SMEARGLE:
    case SPECIES_SMEARGLE_DECORATOR:
        *flag = FLAG_SMEARGLE_USED_TELEPORT;
        return TRUE;
    case SPECIES_ELGYEM:
    case SPECIES_BEHEEYEM:
        *flag = FLAG_ELGYEM_USED_TELEPORT;
        return TRUE;
    case SPECIES_ESPURR:
    case SPECIES_MEOWSTIC_M:
    case SPECIES_MEOWSTIC_F:
        *flag = FLAG_ESPURR_USED_TELEPORT;
        return TRUE;
    default:
        return FALSE;
    }
}

static void SetPartyMonFieldSelectionActions(struct Pokemon *mons, u8 slotId)
{
    bool32 canStopEvo = TRUE;
    u16 targetSpecies = GetEvolutionTargetSpecies(&gPlayerParty[gPartyMenu.slotId], EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO);

    sPartyMenuInternal->numActions = 0;
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUMMARY);

    if (MonKnowsMove(&mons[slotId], MOVE_FLASH))
    {
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_FIELD_MOVES + FIELD_MOVE_FLASH);
    }
    if (MonKnowsMove(&mons[slotId], MOVE_TELEPORT) && VarGet(VAR_BADGE_COUNT) < 7)
    {
        u16 teleportFlag;
        bool8 lineUsed = TryGetTeleportUsageFlag(GetMonData(&mons[slotId], MON_DATA_SPECIES), &teleportFlag);

        if ((!lineUsed || !FlagGet(teleportFlag)) && GetMonData(&mons[slotId], MON_DATA_HP) != 0)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_FIELD_MOVES + FIELD_MOVE_TELEPORT);
    }
    if (MonKnowsMove(&mons[slotId], MOVE_SKETCH))
    {
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_FIELD_MOVES + FIELD_MOVE_SKETCH);
    }
        if (MonKnowsMove(&mons[slotId], MOVE_DOODLE))
    {
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_FIELD_MOVES + FIELD_MOVE_DOODLE);
    }
    if (MonKnowsMove(&mons[slotId], MOVE_MILK_DRINK))
    {
        u16 species = GetMonData(&mons[slotId], MON_DATA_SPECIES);
        bool32 used = FALSE;

        // Check persistent flags per species group. If the flag is set, don't show Milk Drink.
        if (species == SPECIES_MAREEP)
            used = FlagGet(FLAG_MAREEP_USED_MILK_DRINK);
        else if (species == SPECIES_FLAAFFY)
            used = FlagGet(FLAG_MAREEP_USED_MILK_DRINK);
        else if (species == SPECIES_AMPHAROS)
            used = FlagGet(FLAG_MAREEP_USED_MILK_DRINK);
        else if (species == SPECIES_SKIDDO)
            used = FlagGet(FLAG_SKIDDO_USED_MILK_DRINK);
        else if (species == SPECIES_GOGOAT)
            used = FlagGet(FLAG_SKIDDO_USED_MILK_DRINK);
        else if (species == SPECIES_SMEARGLE || species == SPECIES_SMEARGLE_DECORATOR)
            used = FlagGet(FLAG_SMEARGLE_USED_MILK_DRINK);
        else if (species == SPECIES_MILTANK)
            used = FlagGet(FLAG_MILTANK_USED_MILK_DRINK);    
        if (!used)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_FIELD_MOVES + FIELD_MOVE_MILK_DRINK);
    }

    if (!InBattlePike())
    {
        if (GetMonData(&mons[1], MON_DATA_SPECIES) != SPECIES_NONE)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SWITCH);
        if (gPlayerPartyCount > 1
            && !GetMonData(&mons[slotId], MON_DATA_IS_EGG)
            && GetMonData(&mons[slotId], MON_DATA_HP) == 0
            && CountMonsInBox(PARTY_PC_BOX_ID) < PARTY_PC_SLOT_COUNT
            && !IsInEliteFourArea())
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_DEPOSIT);
        if (ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM)))
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MAIL);
        else
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);
        if (MonNeedsHealing(&mons[slotId]) && GetMonData(&mons[slotId], MON_DATA_HP) != 0)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_HEAL);
    }
        if (targetSpecies != SPECIES_NONE && GetMonData(&mons[slotId], MON_DATA_HP) != 0)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_EVOLUTION);

    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
}

static void SetPartyMonLearnMoveSelectionActions(struct Pokemon *mons, u8 slotId)
{
    if (GetMonData(&mons[slotId], MON_DATA_SPECIES) != SPECIES_NONE && HasRelearnerLevelUpMoves(&mons[slotId]))
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_LEVEL_UP_MOVES);

    if (P_ENABLE_MOVE_RELEARNERS || (P_FLAG_EGG_MOVES != 0 && FlagGet(P_FLAG_EGG_MOVES)))
    {
	    if (GetMonData(&mons[slotId], MON_DATA_SPECIES) != SPECIES_NONE && HasRelearnerEggMoves(&mons[slotId]))
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_EGG_MOVES);
    }

    if (P_ENABLE_MOVE_RELEARNERS || P_TM_MOVES_RELEARNER)
    {
        if (GetMonData(&mons[slotId], MON_DATA_SPECIES) != SPECIES_NONE && HasRelearnerTMMoves(&mons[slotId]))
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_TM_MOVES);
    }

    if (P_ENABLE_MOVE_RELEARNERS || (P_FLAG_TUTOR_MOVES != 0 && FlagGet(P_FLAG_TUTOR_MOVES)))
    {
        if (GetMonData(&mons[slotId], MON_DATA_SPECIES) != SPECIES_NONE && HasRelearnerTutorMoves(&mons[slotId]))
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_TUTOR_MOVES);
    }

    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
}

static u8 GetPartyMenuActionsType(struct Pokemon *mon)
{
    u32 actionType;

    switch (gPartyMenu.menuType)
    {
    case PARTY_MENU_TYPE_FIELD:
        if (InMultiPartnerRoom() == TRUE || GetMonData(mon, MON_DATA_IS_EGG))
            actionType = ACTIONS_SWITCH;
        else
            actionType = ACTIONS_NONE; // actions populated by SetPartyMonFieldSelectionActions
        break;
    case PARTY_MENU_TYPE_ENEMY:
        actionType = ACTIONS_SUMMARY_ONLY;
        break;
    case PARTY_MENU_TYPE_IN_BATTLE:
        actionType = GetPartyMenuActionsTypeInBattle(mon);
        break;
    case PARTY_MENU_TYPE_CHOOSE_HALF:
        switch (GetPartySlotEntryStatus(gPartyMenu.slotId))
        {
        default: // Not eligible
            actionType = ACTIONS_SUMMARY_ONLY;
            break;
        case 0: // Eligible
            actionType = ACTIONS_ENTER;
            break;
        case 1: // Already selected
            actionType = ACTIONS_NO_ENTRY;
            break;
        }
        break;
    case PARTY_MENU_TYPE_DAYCARE:
        actionType = (GetMonData(mon, MON_DATA_IS_EGG)) ? ACTIONS_SUMMARY_ONLY : ACTIONS_STORE;
        break;
    case PARTY_MENU_TYPE_UNION_ROOM_REGISTER:
        actionType = ACTIONS_REGISTER;
        break;
    case PARTY_MENU_TYPE_UNION_ROOM_TRADE:
        actionType = ACTIONS_TRADE;
        break;
    case PARTY_MENU_TYPE_SPIN_TRADE:
        actionType = ACTIONS_SPIN_TRADE;
        break;
    case PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS:
        actionType = ACTIONS_TAKEITEM_TOSS;
        break;
    // The following have no selection actions (i.e. they exit immediately upon selection)
    // PARTY_MENU_TYPE_CONTEST
    // PARTY_MENU_TYPE_CHOOSE_MON
    // PARTY_MENU_TYPE_MULTI_SHOWCASE
    // PARTY_MENU_TYPE_MOVE_RELEARNER
    // PARTY_MENU_TYPE_MINIGAME
    default:
        actionType = ACTIONS_NONE;
        break;
    }
    return actionType;
}

// PC box slots use the Summary/Switch/Cancel action set, which is ACTIONS_SWITCH.
static bool8 CreateSelectionWindow(u8 taskId)
{
    struct Pokemon *mon = &GetPartyMenuParty()[gPartyMenu.slotId];
    u16 item;

    if (IsPcSlot(gPartyMenu.slotId))
    {
        u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (!sBerryMode && boxPos == 0xFF)
            return FALSE;

        if (!sBerryMode)
        {
            GetDisplayNameBox(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], gStringVar1);
        }
        else
        {
            u8 berryIndex = gPartyMenu.slotId - PARTY_PC_SLOT_START;
            if (berryIndex >= sBerryCount)
                return FALSE;
            StringCopy(gStringVar1, GetItemName(sBerryItemIds[berryIndex]));
        }
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        sPartyMenuInternal->numActions = 0;
        if (sBerryMode)
        {
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_BERRY_GIVE);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_GIVE_ALL);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
        }
        else if (gPartyMenu.menuType == PARTY_MENU_TYPE_DAYCARE)
        {
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_STORE);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUMMARY);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
        }
        else
        {
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUMMARY);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SWITCH);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);
            if (gPlayerPartyCount < PARTY_SIZE)
                AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_WITHDRAW);
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
        }
        DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
        if (sBerryMode)
        {
            u8 berryIndex = gPartyMenu.slotId - PARTY_PC_SLOT_START;
            u16 count = CountTotalItemQuantityInBag(sBerryItemIds[berryIndex]);
            u8 *str = CopyItemName(sBerryItemIds[berryIndex], gStringVar4);
            *str++ = CHAR_SPACE;
            *str++ = CHAR_LEFT_PAREN;
            str = ConvertIntToDecimalStringN(str, count, STR_CONV_MODE_LEFT_ALIGN, 3);
            *str++ = CHAR_RIGHT_PAREN;
            *str = EOS;
            u8 *windowPtr = &sPartyMenuInternal->windowId[1];
            if (*windowPtr != WINDOW_NONE)
                PartyMenuRemoveWindow(windowPtr);
            *windowPtr = AddWindow(&sDoWhatWithMonMsgWindowTemplate);
            DrawStdFrameWithCustomTileAndPalette(*windowPtr, FALSE, 0x4F, 13);
            AddTextPrinterParameterized(*windowPtr, FONT_NORMAL, gStringVar4, 0, 1, 0, 0);
            ScheduleBgCopyTilemapToVram(2);
        }
        else
        {
            DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
        }
        return TRUE;
    }

    GetMonNickname(mon, gStringVar1);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (gPartyMenu.menuType != PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
    {
        SetPartyMonSelectionActions(GetPartyMenuParty(), gPartyMenu.slotId, GetPartyMenuActionsType(mon));
        DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
        DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
    }
    else
    {
        item = GetMonData(mon, MON_DATA_HELD_ITEM);
        if (item != ITEM_NONE)
        {
            SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));
            DisplaySelectionWindow(SELECTWINDOW_ITEM);
            CopyItemName(item, gStringVar2);
            DisplayPartyMenuStdMessage(PARTY_MSG_ALREADY_HOLDING_ONE);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
            return FALSE;
        }
    }
    return TRUE;
}

static void Task_TryCreateSelectionWindow(u8 taskId)
{
    if (CreateSelectionWindow(taskId))
    {
        gTasks[taskId].data[0] = 0xFF;
        gTasks[taskId].func = Task_HandleSelectionMenuInput;
    }
}

static void Task_ReturnToBerrySelectionAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        ClearStdWindowAndFrameToTransparent(WIN_MSG, FALSE);
        ClearWindowTilemap(WIN_MSG);
        Task_TryCreateSelectionWindow(taskId);
    }
}

// Prints a short notice into the small info window (the same box used for the
// berry name/count display) instead of the full-width message box.
static void DisplayBerryNotice(const u8 *str)
{
    u8 *windowPtr = &sPartyMenuInternal->windowId[1];

    if (*windowPtr != WINDOW_NONE)
        PartyMenuRemoveWindow(windowPtr);
    *windowPtr = AddWindow(&sPartyMenuNoticeWindowTemplate);
    DrawStdFrameWithCustomTileAndPalette(*windowPtr, FALSE, 0x4F, 13);
    AddTextPrinterParameterized(*windowPtr, FONT_NORMAL, str, 0, 1, 0, 0);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_ReturnToBerrySelectionOnDismiss(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        Task_TryCreateSelectionWindow(taskId);
    }
}

// Prints "Gave X Berry"/"Gave X Berries" into the small info window after a
// successful give, pluralizing the berry name based on how many were given.
static void DisplayGaveBerriesNotice(u16 itemId, u32 quantity)
{
    u8 *str = StringCopy(gStringVar4, COMPOUND_STRING("Gave "));
    CopyItemNameHandlePlural(itemId, str, quantity);
    DisplayBerryNotice(gStringVar4);
}

static void Task_AfterBerryGiveNotice(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_BerrySwapYesNo(u8 taskId)
{
    PartyMenuDisplayYesNoMenu();
    gTasks[taskId].func = Task_HandleBerrySwapYesNoInput;
}

static void Task_HandleBerrySwapYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes - swap items
    {
        struct Pokemon *mon = &gPlayerParty[sBerryGiveTarget];
        u16 heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
        u16 berryItemId = gPartyMenu.bagItem;

        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        RemoveBagItem(berryItemId, 1);
        // No room to return held item to bag - undo
        if (AddBagItem(heldItem, 1) == FALSE)
        {
            AddBagItem(berryItemId, 1);
            BufferBagFullCantTakeItemMessage(heldItem);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ReturnToBerryGiveTargetAfterText;
            break;
        }
        SetMonData(mon, MON_DATA_HELD_ITEM, &berryItemId);
        TryItemHoldFormChange(mon, sBerryGiveTarget);
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[sBerryGiveTarget]);
        sBerryGiving = FALSE;
        sBerryGiveFromSlot = -1;
        sBerryGiveTarget = -1;
        gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
        CollectPartyBerries();
        DestroyBerrySlotSprites();
        if (sBerryCount > 0)
            CreateBerrySlotSprites();
        else
            HandleEmptyBerryDisplay(taskId);
        DisplayGaveBerriesNotice(berryItemId, 1);
        gTasks[taskId].func = Task_AfterBerryGiveNotice;
        break;
    }
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1: // No
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        DisplayPartyMenuStdMessage(PARTY_MSG_GIVE_TO_WHICH_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
        break;
    }
}

static void Task_ReturnToBerryGiveTargetAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        ClearStdWindowAndFrameToTransparent(WIN_MSG, FALSE);
        ClearWindowTilemap(WIN_MSG);
        DisplayPartyMenuStdMessage(PARTY_MSG_GIVE_TO_WHICH_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_HandleSelectionMenuInput(u8 taskId)
{
    if (!gPaletteFade.active && MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        s8 input;
        s16 *data = gTasks[taskId].data;

        if (sPartyMenuInternal->numActions <= 3)
            input = Menu_ProcessInputNoWrapAround_other();
        else
            input = ProcessMenuInput_other();

        data[0] = Menu_GetCursorPos();
        switch (input)
        {
        case MENU_NOTHING_CHOSEN:
            break;
        case MENU_B_PRESSED:
            PlaySE(SE_SELECT);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);
            if (sPartyMenuInternal->actions[sPartyMenuInternal->numActions - 1] >= MENU_FIELD_MOVES)
                CursorCb_FieldMove(taskId);
            else if (sPartyMenuInternal->actions[sPartyMenuInternal->numActions - 1] == MENU_CLEAR)
                CursorCb_Clear(taskId);
            else
                sCursorOptions[sPartyMenuInternal->actions[sPartyMenuInternal->numActions - 1]].func(taskId);
            break;
        default:
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);
            if (sPartyMenuInternal->actions[input] >= MENU_FIELD_MOVES)
                CursorCb_FieldMove(taskId);
            else if (sPartyMenuInternal->actions[input] == MENU_CLEAR)
                CursorCb_Clear(taskId);
            else if (sPartyMenuInternal->actions[input] == MENU_CATALOG_PLANT)
                CursorCb_CatalogPlant(taskId);
            else if (sPartyMenuInternal->actions[input] == MENU_CATALOG_SANDY)
                CursorCb_CatalogSandy(taskId);
            else if (sPartyMenuInternal->actions[input] == MENU_CATALOG_TRASH)
                CursorCb_CatalogTrash(taskId);
            else
                sCursorOptions[sPartyMenuInternal->actions[input]].func(taskId);
            break;
        }
    }
}

void OpenEnemyPartyMenuInBattle(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_ENEMY, GetPartyLayoutFromBattleType(), PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_SetUpReshowBattleScreenAfterMenu);
    ReshowBattleScreenDummy();
}

static void CursorCb_Summary(u8 taskId)
{
    PlaySE(SE_SELECT);
    sSummaryReturnSlot = gPartyMenu.slotId;
    sPartyMenuInternal->exitCallback = CB2_ShowPokemonSummaryScreen;
    Task_ClosePartyMenu(taskId);
}

static void CB2_ShowPokemonSummaryScreen(void)
{
    if (IsPcSlot(gPartyMenu.slotId))
    {
        ShowPokemonSummaryScreen(SUMMARY_MODE_BOX, &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][0], GetPcSlotBoxPosition(gPartyMenu.slotId), IN_BOX_COUNT - 1, CB2_ReturnToPartyMenuFromSummaryScreen);
    }
    else if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
    {
        UpdatePartyToBattleOrder();
        ShowPokemonSummaryScreen(SUMMARY_MODE_LOCK_MOVES, GetPartyMenuParty(), gPartyMenu.slotId, GetPartyMenuPartyCount() - 1, CB2_ReturnToPartyMenuFromSummaryScreen);
    }
    else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF || gPartyMenu.menuType == PARTY_MENU_TYPE_ENEMY)
    {
        ShowPokemonSummaryScreen(SUMMARY_MODE_LOCK_MOVES, GetPartyMenuParty(), gPartyMenu.slotId, GetPartyMenuPartyCount() - 1, CB2_ReturnToPartyMenuFromSummaryScreen);
    }
    else
    {
        ShowPokemonSummaryScreen(SUMMARY_MODE_NORMAL, GetPartyMenuParty(), gPartyMenu.slotId, GetPartyMenuPartyCount() - 1, CB2_ReturnToPartyMenuFromSummaryScreen);
    }
}

void CB2_ReturnToPartyMenuFromSummaryScreen(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    if (IsPcSlot(sSummaryReturnSlot))
    {
        s8 pcSlot = GetPcSlotForBoxPosition(gLastViewedMonIndex);
        gPartyMenu.slotId = (pcSlot != -1) ? pcSlot : 0;
    }
    else
    {
        gPartyMenu.slotId = gLastViewedMonIndex;
    }
    InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_DO_WHAT_WITH_MON, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
}

static void CursorCb_Switch(u8 taskId)
{
    if (sBerryMode && !sPartyMenuBerriesOnly)
    {
        PlaySE(SE_SELECT);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        sPendingSwitchAfterBerryExit = TRUE;
        gTasks[taskId].func = Task_HandleChooseMonInput;
        ToggleBerryMode(taskId);
        return;
    }
    // Reset follower steps when the party leader is changed
    if (gPartyMenu.slotId == 0 || gPartyMenu.slotId2 == 0)
        gFollowerSteps = 0;
    PlaySE(SE_SELECT);
    gPartyMenu.action = PARTY_ACTION_SWITCH;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuStdMessage(PARTY_MSG_MOVE_TO_WHERE);
    AnimatePartySlot(gPartyMenu.slotId, 1);
    gPartyMenu.slotId2 = gPartyMenu.slotId;
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

#define tSlot1Left     data[0]
#define tSlot1Top      data[1]
#define tSlot1Width    data[2]
#define tSlot1Height   data[3]
#define tSlot2Left     data[4]
#define tSlot2Top      data[5]
#define tSlot2Width    data[6]
#define tSlot2Height   data[7]
#define tSlot1Offset   data[8]
#define tSlot2Offset   data[9]
#define tSlot1SlideDir data[10]
#define tSlot2SlideDir data[11]

static void SwitchSelectedMons(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 windowIds[2];

    if (gPartyMenu.slotId2 == gPartyMenu.slotId)
    {
        FinishTwoMonAction(taskId);
    }
    else if (IsPcSlot(gPartyMenu.slotId) || IsPcSlot(gPartyMenu.slotId2))
    {
        // PC-involved switches use a quick shrink/grow animation instead of the party-only slide animation.
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_HandlePcSwitchAnimation;
        StartPartyMenuSwitchSpriteShrink(sPartyMenuBoxes[gPartyMenu.slotId].monSpriteId);
        StartPartyMenuSwitchSpriteShrink(sPartyMenuBoxes[gPartyMenu.slotId2].monSpriteId);
    }
    else
    {
        // Initialize switching party mons slide animation
        windowIds[0] = sPartyMenuBoxes[gPartyMenu.slotId].windowId;
        tSlot1Left = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_LEFT);
        tSlot1Top = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_TOP);
        tSlot1Width = GetWindowAttribute(windowIds[0], WINDOW_WIDTH);
        tSlot1Height = GetWindowAttribute(windowIds[0], WINDOW_HEIGHT);
        tSlot1Offset = 0;
        if (tSlot1Width == 10)
            tSlot1SlideDir = -1;
        else
            tSlot1SlideDir = 1;
        windowIds[1] = sPartyMenuBoxes[gPartyMenu.slotId2].windowId;
        tSlot2Left = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_LEFT);
        tSlot2Top = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_TOP);
        tSlot2Width = GetWindowAttribute(windowIds[1], WINDOW_WIDTH);
        tSlot2Height = GetWindowAttribute(windowIds[1], WINDOW_HEIGHT);
        tSlot2Offset = 0;
        if (tSlot2Width == 10)
            tSlot2SlideDir = -1;
        else
            tSlot2SlideDir = 1;
        sSlot1TilemapBuffer = Alloc(tSlot1Width * (tSlot1Height << 1));
        sSlot2TilemapBuffer = Alloc(tSlot2Width * (tSlot2Height << 1));
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        ClearWindowTilemap(windowIds[0]);
        ClearWindowTilemap(windowIds[1]);
        gPartyMenu.action = PARTY_ACTION_SWITCHING;
        AnimatePartySlot(gPartyMenu.slotId, 1);
        AnimatePartySlot(gPartyMenu.slotId2, 1);
        SlidePartyMenuBoxOneStep(taskId);
        gTasks[taskId].func = Task_SlideSelectedSlotsOffscreen;
    }
}

// returns FALSE if the slot has slid fully offscreen / back onscreen
static bool8 TryMovePartySlot(s16 x, s16 width, u8 *leftMove, u8 *newX, u8 *newWidth)
{
    if (x + width < 0)
        return FALSE;
    if (x >= 32)
        return FALSE;

    if (x < 0)
    {
        *leftMove = x * -1;
        *newX = 0;
        *newWidth = width + x;
    }
    else
    {
        *leftMove = 0;
        *newX = x;
        if (x + width >= 32)
            *newWidth = 32 - x;
        else
            *newWidth = width;

    }
    return TRUE;
}

static void MoveAndBufferPartySlot(const void *rectSrc, s16 x, s16 y, s16 width, s16 height, s16 dir)
{
    u8 srcX, newX, newWidth;

    if (TryMovePartySlot(x, width, &srcX, &newX, &newWidth))
    {
        FillBgTilemapBufferRect_Palette0(0, 0, newX, y, newWidth, height);
        if (TryMovePartySlot(x + dir, width, &srcX, &newX, &newWidth))
            CopyRectToBgTilemapBufferRect(0, rectSrc, srcX, 0, width, height, newX, y, newWidth, height, 17, 0, 0);
    }
}

static void MovePartyMenuBoxSprites(struct PartyMenuBox *menuBox, s16 offset)
{
    gSprites[menuBox->pokeballSpriteId].x2 += offset * 8;
    gSprites[menuBox->itemSpriteId].x2 += offset * 8;
    gSprites[menuBox->monSpriteId].x2 += offset * 8;
    gSprites[menuBox->statusSpriteId].x2 += offset * 8;
}

static void SlidePartyMenuBoxSpritesOneStep(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tSlot1SlideDir != 0)
        MovePartyMenuBoxSprites(&sPartyMenuBoxes[gPartyMenu.slotId], tSlot1SlideDir);
    if (tSlot2SlideDir != 0)
        MovePartyMenuBoxSprites(&sPartyMenuBoxes[gPartyMenu.slotId2], tSlot2SlideDir);
}

static void SlidePartyMenuBoxOneStep(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tSlot1SlideDir != 0)
        MoveAndBufferPartySlot(sSlot1TilemapBuffer, tSlot1Left + tSlot1Offset, tSlot1Top, tSlot1Width, tSlot1Height, tSlot1SlideDir);
    if (tSlot2SlideDir != 0)
        MoveAndBufferPartySlot(sSlot2TilemapBuffer, tSlot2Left + tSlot2Offset, tSlot2Top, tSlot2Width, tSlot2Height, tSlot2SlideDir);
    ScheduleBgCopyTilemapToVram(0);
}

static void Task_SlideSelectedSlotsOffscreen(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u16 slidingSlotPositions[2];

    SlidePartyMenuBoxOneStep(taskId);
    SlidePartyMenuBoxSpritesOneStep(taskId);
    tSlot1Offset += tSlot1SlideDir;
    tSlot2Offset += tSlot2SlideDir;
    slidingSlotPositions[0] = tSlot1Left + tSlot1Offset;
    slidingSlotPositions[1] = tSlot2Left + tSlot2Offset;

    // Both slots have slid offscreen
    if (slidingSlotPositions[0] > 33 && slidingSlotPositions[1] > 33)
    {
        tSlot1SlideDir *= -1;
        tSlot2SlideDir *= -1;
        SwitchPartyMon();
        DisplayPartyPokemonData(gPartyMenu.slotId);
        DisplayPartyPokemonData(gPartyMenu.slotId2);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreen;
    }
}

static void Task_SlideSelectedSlotsOnscreen(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    SlidePartyMenuBoxOneStep(taskId);
    SlidePartyMenuBoxSpritesOneStep(taskId);

    // Both slots have slid back onscreen
    if (tSlot1SlideDir == 0 && tSlot2SlideDir == 0)
    {
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        ScheduleBgCopyTilemapToVram(0);
        Free(sSlot1TilemapBuffer);
        Free(sSlot2TilemapBuffer);
        FinishTwoMonAction(taskId);
    }
    // Continue sliding
    else
    {
        tSlot1Offset += tSlot1SlideDir;
        tSlot2Offset += tSlot2SlideDir;
        if (tSlot1Offset == 0)
            tSlot1SlideDir = 0;
        if (tSlot2Offset == 0)
            tSlot2SlideDir = 0;
    }
}

static void SwitchMenuBoxSprites(u8 *spriteIdPtr1, u8 *spriteIdPtr2)
{
    u8 spriteIdBuffer = *spriteIdPtr1;
    u16 xBuffer1, yBuffer1, xBuffer2, yBuffer2;

    *spriteIdPtr1 = *spriteIdPtr2;
    *spriteIdPtr2 = spriteIdBuffer;
    xBuffer1 = gSprites[*spriteIdPtr1].x;
    yBuffer1 = gSprites[*spriteIdPtr1].y;
    xBuffer2 = gSprites[*spriteIdPtr1].x2;
    yBuffer2 = gSprites[*spriteIdPtr1].y2;
    gSprites[*spriteIdPtr1].x = gSprites[*spriteIdPtr2].x;
    gSprites[*spriteIdPtr1].y = gSprites[*spriteIdPtr2].y;
    gSprites[*spriteIdPtr1].x2 = gSprites[*spriteIdPtr2].x2;
    gSprites[*spriteIdPtr1].y2 = gSprites[*spriteIdPtr2].y2;
    gSprites[*spriteIdPtr2].x = xBuffer1;
    gSprites[*spriteIdPtr2].y = yBuffer1;
    gSprites[*spriteIdPtr2].x2 = xBuffer2;
    gSprites[*spriteIdPtr2].y2 = yBuffer2;
}

// Swaps the party mon in `partySlot` with the box mon at `boxPos` in Box 1.
static void SwitchPcAndPartyMon(u8 partySlot, u8 boxPos)
{
    struct Pokemon tmp;
    struct Pokemon tmpBox;

    tmp = gPlayerParty[partySlot];
    BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &tmpBox);
    gPlayerParty[partySlot] = tmpBox;
    gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos] = tmp.box;
}

// Destroys all sprites attached to a party menu box so they can be recreated.
// The tile sheets and palettes used by these sprites are shared across all
// boxes and loaded once at menu init, so they are NOT freed here; only the
// sprite entries (and the mon icon's individually-allocated tiles) are.
static void DestroyPartyMenuBoxSprites(u8 slot)
{
    struct PartyMenuBox *box = &sPartyMenuBoxes[slot];
    u8 spriteIds[4] = {box->monSpriteId, box->itemSpriteId, box->pokeballSpriteId, box->statusSpriteId};
    u8 i;

    for (i = 0; i < 4; i++)
    {
        if (spriteIds[i] != SPRITE_NONE)
        {
            struct Sprite *sprite = &gSprites[spriteIds[i]];
            if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
            {
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->oam.matrixNum = 0;
            }

            if (i == 0)
                FreeAndDestroyMonIconSprite(sprite);
            else
                DestroySprite(sprite);
        }
    }
    box->monSpriteId = SPRITE_NONE;
    box->itemSpriteId = SPRITE_NONE;
    box->pokeballSpriteId = SPRITE_NONE;
    box->statusSpriteId = SPRITE_NONE;
}

static const union AffineAnimCmd sAffineAnim_PartyMenuSwitch_Shrink[] =
{
    AFFINEANIMCMD_FRAME(-0x10, -0x10, 0, 15),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sAffineAnim_PartyMenuSwitch_Grow[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 0),
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 15),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_PartyMenuSwitch[] =
{
    sAffineAnim_PartyMenuSwitch_Shrink,
    sAffineAnim_PartyMenuSwitch_Grow
};

static bool8 IsPartyMenuSwitchSpriteAnimDone(u8 spriteId)
{
    if (spriteId == SPRITE_NONE)
        return TRUE;
    return gSprites[spriteId].affineAnimEnded;
}

static void StartPartyMenuSwitchSpriteShrink(u8 spriteId)
{
    if (spriteId == SPRITE_NONE)
        return;

    struct Sprite *sprite = &gSprites[spriteId];
    if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
    {
        FreeOamMatrix(sprite->oam.matrixNum);
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        sprite->oam.matrixNum = 0;
    }

    sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
    InitSpriteAffineAnim(sprite);
    sprite->affineAnims = sAffineAnims_PartyMenuSwitch;
    StartSpriteAffineAnim(sprite, 0);
}

static void StartPartyMenuSwitchSpriteGrow(u8 spriteId)
{
    if (spriteId == SPRITE_NONE)
        return;

    struct Sprite *sprite = &gSprites[spriteId];
    if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
    {
        FreeOamMatrix(sprite->oam.matrixNum);
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        sprite->oam.matrixNum = 0;
    }

    sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
    InitSpriteAffineAnim(sprite);
    SetOamMatrixRotationScaling(sprite->oam.matrixNum, 0x10, 0x10, 0);
    sprite->affineAnims = sAffineAnims_PartyMenuSwitch;
    StartSpriteAffineAnim(sprite, 1);
}

static void Task_HandlePcSwitchAnimation(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 slot1 = gPartyMenu.slotId;
    u8 slot2 = gPartyMenu.slotId2;

    if (data[0] == 0)
    {
        if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[slot1].monSpriteId)
        && IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[slot2].monSpriteId))
        {
            SwitchPartyMon();
            RefreshPartyMenuBoxAfterSwitchWithGrow(slot1);
            RefreshPartyMenuBoxAfterSwitchWithGrow(slot2);
            data[0] = 1;
        }
        return;
    }

    if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[slot1].monSpriteId)
    && IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[slot2].monSpriteId))
    {
        FinishTwoMonAction(taskId);
    }
}

static void RefreshPartyMenuBoxAfterSwitchWithGrow(u8 slot)
{
    struct PartyMenuBox *box = &sPartyMenuBoxes[slot];

    RefreshPartyMenuBoxAfterSwitch(slot);
    StartPartyMenuSwitchSpriteGrow(box->monSpriteId);
    gSprites[box->monSpriteId].invisible = FALSE;
}

static void RefreshPartyMenuBoxAfterSwitch(u8 slot)
{
    struct PartyMenuBox *box = &sPartyMenuBoxes[slot];

    DestroyPartyMenuBoxSprites(slot);

    if (!IsPcSlot(slot))
    {
        // Empty-slot blit uses color key 0, so clear leftover text/HP first.
        if (GetMonData(&GetPartyMenuParty()[slot], MON_DATA_SPECIES) == SPECIES_NONE)
        {
            FillWindowPixelBuffer(box->windowId, PIXEL_FILL(0));
            DrawEmptySlot(box->windowId);
            LoadPartyBoxPalette(box, PARTY_PAL_NO_MON);
        }
        else
        {
            DisplayPartyPokemonData(slot);
        }
        CopyWindowToVram(box->windowId, COPYWIN_GFX);
        PutWindowTilemap(box->windowId);
    }
    CreatePartyMonSprites(slot);
    AnimatePartySlot(slot, 0);
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
        ScheduleBgCopyTilemapToVram(2);
    else
        ScheduleBgCopyTilemapToVram(0);
}

static void SwitchPartyMon(void)
{
    struct PartyMenuBox *menuBoxes[2];
    struct Pokemon *mon1, *mon2;
    struct Pokemon *monBuffer;
    struct BoxPokemon boxBuffer;
    u8 boxPos1, boxPos2;

    menuBoxes[0] = &sPartyMenuBoxes[gPartyMenu.slotId];
    menuBoxes[1] = &sPartyMenuBoxes[gPartyMenu.slotId2];

    if (IsPcSlot(gPartyMenu.slotId) && IsPcSlot(gPartyMenu.slotId2))
    {
        // Swap the contents of two Box 1 positions
        boxPos1 = GetPcSlotBoxPosition(gPartyMenu.slotId);
        boxPos2 = GetPcSlotBoxPosition(gPartyMenu.slotId2);
        boxBuffer = gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos1];
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos1] = gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos2];
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos2] = boxBuffer;
    }
    else if (IsPcSlot(gPartyMenu.slotId))
    {
        SwitchPcAndPartyMon(gPartyMenu.slotId2, GetPcSlotBoxPosition(gPartyMenu.slotId));
    }
    else if (IsPcSlot(gPartyMenu.slotId2))
    {
        SwitchPcAndPartyMon(gPartyMenu.slotId, GetPcSlotBoxPosition(gPartyMenu.slotId2));
    }
    else
    {
        mon1 = &gPlayerParty[gPartyMenu.slotId];
        mon2 = &gPlayerParty[gPartyMenu.slotId2];
        monBuffer = Alloc(sizeof(struct Pokemon));
        *monBuffer = *mon1;
        *mon1 = *mon2;
        *mon2 = *monBuffer;
        Free(monBuffer);
        SwitchMenuBoxSprites(&menuBoxes[0]->pokeballSpriteId, &menuBoxes[1]->pokeballSpriteId);
        SwitchMenuBoxSprites(&menuBoxes[0]->itemSpriteId, &menuBoxes[1]->itemSpriteId);
        SwitchMenuBoxSprites(&menuBoxes[0]->monSpriteId, &menuBoxes[1]->monSpriteId);
        SwitchMenuBoxSprites(&menuBoxes[0]->statusSpriteId, &menuBoxes[1]->statusSpriteId);
    }
}

// Finish switching mons or using Softboiled
static void FinishTwoMonAction(u8 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId = gPartyMenu.slotId2;
    AnimatePartySlot(gPartyMenu.slotId2, 1);
    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

u8 GetFirstEmptyPartySlot(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == SPECIES_NONE)
            return i;
    }
    return PARTY_SIZE;
}

static u8 GetFirstEmptyBoxPosition(u8 boxId)
{
    u8 i;

    for (i = 0; i < IN_BOX_COUNT; i++)
    {
        if (!GetBoxMonData(&gPokemonStoragePtr->boxes[boxId][i], MON_DATA_SANITY_HAS_SPECIES))
            return i;
    }
    return 0xFF;
}

// Returns the PC slot index (0..PARTY_PC_SLOT_COUNT-1) that a newly-occupied box position will appear in.
static u8 GetPcSlotIndexForNewBoxPosition(u8 boxPos)
{
    u8 i;
    u8 count = 0;

    for (i = 0; i < boxPos; i++)
    {
        if (GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][i], MON_DATA_SANITY_HAS_SPECIES))
            count++;
    }
    return count;
}

// Moves a Box 1 Pokémon into an empty party slot and clears the box position.
static void WithdrawPcMon(u8 partySlot, u8 boxPos)
{
    BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &gPlayerParty[partySlot]);
    ZeroBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos]);
}

// Moves a party Pokémon into an empty Box 1 position and clears the party slot.
static void DepositPartyMon(u8 partySlot, u8 boxPos)
{
    gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos] = gPlayerParty[partySlot].box;
    ZeroMonData(&gPlayerParty[partySlot]);
}

static void Task_HandlePcWithdrawAnimation(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 pcSlot = gPartyMenu.slotId;
    u8 partySlot = gPartyMenu.slotId2;
    u8 boxPos;
    u8 i;

    if (data[0] == 0)
    {
        if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[pcSlot].monSpriteId))
        {
            // Resolve box position before clearing the PC mon.
            boxPos = GetPcSlotBoxPosition(pcSlot);
            WithdrawPcMon(partySlot, boxPos);
            CalculatePlayerPartyCount();
            RefreshPartyMenuBoxAfterSwitchWithGrow(partySlot);
            for (i = PARTY_PC_SLOT_START; i < PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT; i++)
                RefreshPartyMenuBoxAfterSwitch(i);
            data[0] = 1;
        }
        return;
    }

    if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[partySlot].monSpriteId))
    {
        FinishTwoMonAction(taskId);
    }
}

static void Task_HandlePcDepositAnimation(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 partySlot = gPartyMenu.slotId;
    u8 pcSlot = gPartyMenu.slotId2;
    u8 boxPos;
    u8 i;

    if (data[0] == 0)
    {
        if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[partySlot].monSpriteId))
        {
            // Destination is still empty; do not use GetPcSlotBoxPosition here.
            boxPos = GetFirstEmptyBoxPosition(PARTY_PC_BOX_ID);
            DepositPartyMon(partySlot, boxPos);
            CompactPartySlots();
            CalculatePlayerPartyCount();
            for (i = partySlot; i < PARTY_SIZE; i++)
                RefreshPartyMenuBoxAfterSwitch(i);
            RefreshPartyMenuBoxAfterSwitchWithGrow(pcSlot);
            for (i = PARTY_PC_SLOT_START; i < PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT; i++)
            {
                if (i != pcSlot)
                    RefreshPartyMenuBoxAfterSwitch(i);
            }
            data[0] = 1;
        }
        return;
    }

    if (IsPartyMenuSwitchSpriteAnimDone(sPartyMenuBoxes[pcSlot].monSpriteId))
    {
        FinishTwoMonAction(taskId);
    }
}

static void CursorCb_Withdraw(u8 taskId)
{
    u8 partySlot = GetFirstEmptyPartySlot();
    u8 pcSlot = gPartyMenu.slotId;

    if (partySlot >= PARTY_SIZE)
        return;

    if (pcSlot == 0 || partySlot == 0)
        gFollowerSteps = 0;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    gPartyMenu.slotId2 = partySlot;
    AnimatePartySlot(pcSlot, 1);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = Task_HandlePcWithdrawAnimation;
    StartPartyMenuSwitchSpriteShrink(sPartyMenuBoxes[pcSlot].monSpriteId);
}

static void CursorCb_Deposit(u8 taskId)
{
    if (sBerryMode && !sPartyMenuBerriesOnly)
    {
        PlaySE(SE_SELECT);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        sPendingDepositAfterBerryExit = TRUE;
        gTasks[taskId].func = Task_HandleChooseMonInput;
        ToggleBerryMode(taskId);
        return;
    }

    u8 boxPos = GetFirstEmptyBoxPosition(PARTY_PC_BOX_ID);
    u8 partySlot = gPartyMenu.slotId;
    u8 pcSlotIndex;

    if (boxPos == 0xFF)
        return;

    pcSlotIndex = GetPcSlotIndexForNewBoxPosition(boxPos);
    if (pcSlotIndex >= PARTY_PC_SLOT_COUNT)
        return;

    if (partySlot == 0)
        gFollowerSteps = 0;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    gPartyMenu.slotId2 = PARTY_PC_SLOT_START + pcSlotIndex;
    AnimatePartySlot(partySlot, 1);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = Task_HandlePcDepositAnimation;
    StartPartyMenuSwitchSpriteShrink(sPartyMenuBoxes[partySlot].monSpriteId);
}

static void CursorCb_GiveBerry(u8 taskId)
{
    u8 pcSlotIndex = gPartyMenu.slotId - PARTY_PC_SLOT_START;

    if (pcSlotIndex >= sBerryCount)
        return;

    u16 berryItemId = sBerryItemIds[pcSlotIndex];
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];

    for (u8 i = 0; i < pocket->capacity; i++)
    {
        if (pocket->itemSlots[i].itemId == berryItemId && pocket->itemSlots[i].quantity > 0)
        {
            PlaySE(SE_SELECT);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
            sBerryGiving = TRUE;
            sBerryGiveTarget = -1;
            sBerryGiveFromSlot = pcSlotIndex;
            gPartyMenu.bagItem = berryItemId;
            gPartyMenu.action = PARTY_ACTION_GIVE_PC_ITEM;
            DisplayPartyMenuStdMessage(PARTY_MSG_GIVE_TO_WHICH_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
            return;
        }
    }
    PlaySE(SE_FAILURE);
}

static void CursorCb_GiveAllBerries(u8 taskId)
{
    u8 berryIndex = gPartyMenu.slotId - PARTY_PC_SLOT_START;
    u16 berryItemId;
    u8 monsToGive = 0;
    u8 i;

    if (berryIndex >= sBerryCount)
        return;

    berryItemId = sBerryItemIds[berryIndex];
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
            && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0
            && GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_NONE
            && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            monsToGive++;
    }

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);

    if (monsToGive == 0)
    {
        DisplayPartyMenuMessage(gText_NoPokemonToGiveItem, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToBerrySelectionAfterText;
        return;
    }

    if (!CheckBagHasItem(berryItemId, monsToGive))
    {
        DisplayBerryNotice(gText_NotEnoughBerries);
        gTasks[taskId].func = Task_ReturnToBerrySelectionOnDismiss;
        return;
    }

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
            && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0
            && GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == ITEM_NONE
            && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &berryItemId);
            UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
        }
    }
    RemoveBagItem(berryItemId, monsToGive);

    CollectPartyBerries();
    DestroyBerrySlotSprites();
    if (sBerryCount > 0)
    {
        CreateBerrySlotSprites();
        if (gPartyMenu.slotId >= PARTY_PC_SLOT_START && gPartyMenu.slotId < PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT)
            AnimatePartySlot(gPartyMenu.slotId, 1);
    }
    else
        HandleEmptyBerryDisplay(taskId);
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    DisplayGaveBerriesNotice(berryItemId, monsToGive);
    gTasks[taskId].func = Task_AfterBerryGiveNotice;
}

#undef tSlot1Left
#undef tSlot1Top
#undef tSlot1Width
#undef tSlot1Height
#undef tSlot2Left
#undef tSlot2Top
#undef tSlot2Width
#undef tSlot2Height
#undef tSlot1Offset
#undef tSlot2Offset
#undef tSlot1SlideDir
#undef tSlot2SlideDir

static void CursorCb_Cancel1(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_DAYCARE)
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON_2);
    else
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void OpenPcItemSubmenu(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    sPartyMenuInternal->numActions = 0;
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_PC_GIVE);
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_PC_TAKE);
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_PC_MOVE);
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL2);
    DisplaySelectionWindow(SELECTWINDOW_ITEM);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_ITEM);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_Item(u8 taskId)
{
    if (IsPcSlot(gPartyMenu.slotId))
    {
        OpenPcItemSubmenu(taskId);
        return;
    }
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ITEM);
    DisplaySelectionWindow(SELECTWINDOW_ITEM);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_ITEM);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_Give(u8 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_SelectBagItemToGive;
    Task_ClosePartyMenu(taskId);
}

static void CB2_SelectBagItemToGive(void)
{
    if (CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE)
        GoToBagMenu(ITEMMENULOCATION_PARTY, POCKETS_COUNT, CB2_GiveHoldItem);
    else
        GoToBattlePyramidBagMenu(PYRAMIDBAG_LOC_PARTY, CB2_GiveHoldItem);
}

static void CB2_GiveHoldItem(void)
{
    if (gSpecialVar_ItemId == ITEM_NONE)
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
    }
    else
    {
        sPartyMenuItemId = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);

        // Already holding item
        if (sPartyMenuItemId != ITEM_NONE)
        {
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_SwitchHoldItemsPrompt, gPartyMenu.exitCallback);
        }
        // Give mail
        else if (ItemIsMail(gSpecialVar_ItemId))
        {
            RemoveBagItem(gSpecialVar_ItemId, 1);
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            CB2_WriteMailToGiveMon();
        }
        // Give item
        else
        {
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_GiveHoldItem, gPartyMenu.exitCallback);
        }
    }
}

static void Task_GiveHoldItem(u8 taskId)
{
    u16 item;

    if (!gPaletteFade.active)
    {
        item = gSpecialVar_ItemId;
        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], item, FALSE, 0);
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
        RemoveBagItem(item, 1);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void Task_SwitchHoldItemsPrompt(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DisplayAlreadyHoldingItemSwitchMessage(&gPlayerParty[gPartyMenu.slotId], sPartyMenuItemId, TRUE);
        gTasks[taskId].func = Task_SwitchItemsYesNo;
    }
}

static void Task_SwitchHoldItemsPromptPC(u8 taskId)
{
    u8 boxPos;

    if (!gPaletteFade.active)
    {
        boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (boxPos != 0xFF)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];
            DisplayAlreadyHoldingItemSwitchMessageBox(boxMon, sPartyMenuItemId, TRUE);
        }
        gTasks[taskId].func = Task_SwitchItemsYesNoPC;
    }
}

static void Task_SwitchItemsYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSwitchItemsYesNoInput;
    }
}

static void Task_HandleSwitchItemsYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes, switch items
        RemoveBagItem(gSpecialVar_ItemId, 1);

        // No room to return held item to bag
        if (AddBagItem(sPartyMenuItemId, 1) == FALSE)
        {
            AddBagItem(gSpecialVar_ItemId, 1);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        // Giving mail
        else if (ItemIsMail(gSpecialVar_ItemId))
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            gTasks[taskId].func = Task_WriteMailToGiveMonAfterText;
        }
        // Giving item
        else
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            DisplaySwitchedHeldItemMessage(gSpecialVar_ItemId, sPartyMenuItemId, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1: // No
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void Task_WriteMailToGiveMonAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMon;
        Task_ClosePartyMenu(taskId);
    }
}

static void CB2_WriteMailToGiveMon(void)
{
    u8 mail = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL);

    DoEasyChatScreen(
        EASY_CHAT_TYPE_MAIL,
        gSaveBlock1Ptr->mail[mail].words,
        CB2_ReturnToPartyMenuFromWritingMail,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void CB2_ReturnToPartyMenuFromWritingMail(void)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    // Canceled writing mail
    if (gSpecialVar_Result == FALSE)
    {
        TakeMailFromMon(mon);
        SetMonData(mon, MON_DATA_HELD_ITEM, &sPartyMenuItemId);
        RemoveBagItem(sPartyMenuItemId, 1);
        AddBagItem(item, 1);
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_CHOOSE_MON, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
    }
    // Wrote mail
    else
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_DisplayGaveMailFromPartyMessage, gPartyMenu.exitCallback);
    }
}

// Nearly redundant with Task_DisplayGaveMailFromBagMessgae
static void Task_DisplayGaveMailFromPartyMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sPartyMenuItemId == ITEM_NONE)
            DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId, FALSE, 0);
        else
            DisplaySwitchedHeldItemMessage(gSpecialVar_ItemId, sPartyMenuItemId, FALSE);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void Task_UpdateHeldItemSprite(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        TryRefreshBerryDisplay();
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
        {
            if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
                DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            else
                DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_DONT_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        }
        Task_ReturnToChooseMonAfterText(taskId);
    }
}

// Like Task_UpdateHeldItemSprite, but ends by waiting for the player to
// dismiss a small-box notice instead of a full-width message.
static void Task_UpdateTakenItemSpriteAndAwaitNoticeDismiss(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
    TryRefreshBerryDisplay();
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
    {
        if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
            DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        else
            DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_DONT_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    }
    gTasks[taskId].func = Task_AfterBerryGiveNotice;
}

// Like Task_UpdateHeldItemSprite, but for PC box slots, which must not index
// gPlayerParty with a PC slot id.
static void Task_UpdateHeldItemSpritePC(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (boxPos != 0xFF)
            UpdatePartyMonHeldItemSpritePC(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &sPartyMenuBoxes[gPartyMenu.slotId]);
        TryRefreshBerryDisplay();
        Task_ReturnToChooseMonAfterText(taskId);
    }
}

// Like Task_UpdateTakenItemSpriteAndAwaitNoticeDismiss, but for PC box slots.
static void Task_UpdateTakenItemSpriteAndAwaitNoticeDismissPC(u8 taskId)
{
    u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    if (boxPos != 0xFF)
        UpdatePartyMonHeldItemSpritePC(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &sPartyMenuBoxes[gPartyMenu.slotId]);
    TryRefreshBerryDisplay();
    gTasks[taskId].func = Task_AfterBerryGiveNotice;
}

static void CursorCb_TakeItem(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    switch (TryTakeMonItem(mon))
    {
    case 0: // Not holding item
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
        break;
    case 1: // No room to take item
        BufferBagFullCantTakeItemMessage(item);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
        break;
    default: // Took item
        CopyItemName(item, gStringVar2);
        StringExpandPlaceholders(gStringVar4, sText_ReceivedTheItem);
        DisplayBerryNotice(gStringVar4);
        gTasks[taskId].func = Task_UpdateTakenItemSpriteAndAwaitNoticeDismiss;
        break;
    }
}

static void CursorCb_Toss(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (item == ITEM_NONE)
    {
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
    else
    {
        CopyItemName(item, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_ThrowAwayItem);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_TossHeldItemYesNo;
    }
}

static void CursorCb_PCGive(u8 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_SelectBagItemToGivePC;
    Task_ClosePartyMenu(taskId);
}

static void CB2_SelectBagItemToGivePC(void)
{
    if (CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE)
        GoToBagMenu(ITEMMENULOCATION_PARTY, POCKETS_COUNT, CB2_GiveHoldItemPC);
    else
        GoToBattlePyramidBagMenu(PYRAMIDBAG_LOC_PARTY, CB2_GiveHoldItemPC);
}

static void CB2_GiveHoldItemPC(void)
{
    u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    if (boxPos == 0xFF)
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, gPartyMenu.exitCallback);
        return;
    }

    struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];

    if (gSpecialVar_ItemId == ITEM_NONE)
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
    }
    else
    {
        u16 heldItem = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);

        // Already holding item
        if (heldItem != ITEM_NONE)
        {
            sPartyMenuItemId = heldItem;
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_SwitchHoldItemsPromptPC, gPartyMenu.exitCallback);
        }
        // Give item
        else
        {
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_GiveHoldItemPC, gPartyMenu.exitCallback);
        }
    }
}

static void Task_GiveHoldItemPC(u8 taskId)
{
    u16 item;

    if (!gPaletteFade.active)
    {
        u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (boxPos != 0xFF)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];

            item = gSpecialVar_ItemId;
            DisplayGaveHeldItemMessageBox(boxMon, item, FALSE, 0);
            SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &item);
            RemoveBagItem(item, 1);
        }
        gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
    }
}

static void Task_SwitchItemsYesNoPC(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_SwitchItemsYesNoPCInput;
    }
}

static void Task_SwitchItemsYesNoPCInput(u8 taskId)
{
    u8 boxPos;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes
        PlaySE(SE_SELECT);
        boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (boxPos == 0xFF)
        {
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            break;
        }
        RemoveBagItem(gSpecialVar_ItemId, 1);
        // No room to return held item to bag
        if (AddBagItem(sPartyMenuItemId, 1) == FALSE)
        {
            AddBagItem(gSpecialVar_ItemId, 1);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        else
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];

            SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &gSpecialVar_ItemId);
            DisplaySwitchedHeldItemMessage(gSpecialVar_ItemId, sPartyMenuItemId, TRUE);
            gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
            gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
        }
        break;
    case MENU_B_PRESSED:
    case 1: // No
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void CursorCb_PCTakeItem(u8 taskId)
{
    u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    struct BoxPokemon *boxMon;
    u16 item;

    if (boxPos == 0xFF)
        return;

    boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];
    item = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);

    if (item == ITEM_NONE)
    {
        GetDisplayNameBox(boxMon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
    }
    else
    {
        // Try to take item to bag
        if (AddBagItem(item, 1) == FALSE)
        {
            BufferBagFullCantTakeItemMessage(item);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
        }
        else
        {
            SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &(u16){ITEM_NONE});
            CopyItemName(item, gStringVar2);
            StringExpandPlaceholders(gStringVar4, sText_ReceivedTheItem);
            DisplayBerryNotice(gStringVar4);
            gTasks[taskId].func = Task_UpdateTakenItemSpriteAndAwaitNoticeDismissPC;
        }
    }
}

static void Task_TossHeldItemYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleTossHeldItemYesNoInput;
    }
}

static void Task_HandleTossHeldItemYesNoInput(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        CopyItemName(GetMonData(mon, MON_DATA_HELD_ITEM), gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_ItemThrownAway);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_TossHeldItem;
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void Task_TossHeldItem(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        u16 item = ITEM_NONE;

        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_DONT_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void CursorCb_Mail(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MAIL);
    DisplaySelectionWindow(SELECTWINDOW_MAIL);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MAIL);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_Read(u8 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_ReadHeldMail;
    Task_ClosePartyMenu(taskId);
}

static void CB2_ReadHeldMail(void)
{
    ReadMail(&gSaveBlock1Ptr->mail[GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL)], CB2_ReturnToPartyMenuFromReadingMail, TRUE);
}

static void CB2_ReturnToPartyMenuFromReadingMail(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_DO_WHAT_WITH_MON, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
}

static void CursorCb_TakeMail(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuMessage(gText_SendMailToPC, TRUE);
    gTasks[taskId].func = Task_SendMailToPCYesNo;
}

static void Task_SendMailToPCYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSendMailToPCYesNoInput;
    }
}

static void Task_HandleSendMailToPCYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes, send to PC
        if (TakeMailFromMonAndSave(&gPlayerParty[gPartyMenu.slotId]) != MAIL_NONE)
        {
            DisplayPartyMenuMessage(gText_MailSentToPC, FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        else
        {
            DisplayPartyMenuMessage(gText_PCMailboxFull, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        DisplayPartyMenuMessage(gText_MailMessageWillBeLost, TRUE);
        gTasks[taskId].func = Task_LoseMailMessageYesNo;
        break;
    }
}

static void Task_LoseMailMessageYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleLoseMailMessageYesNoInput;
    }
}

static void Task_HandleLoseMailMessageYesNoInput(u8 taskId)
{
    u16 item;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes, lose mail message
        item = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
        if (AddBagItem(item, 1) == TRUE)
        {
            TakeMailFromMon(&gPlayerParty[gPartyMenu.slotId]);
            DisplayPartyMenuMessage(gText_MailTakenFromPkmn, FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        else
        {
            BufferBagFullCantTakeItemMessage(item);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void CursorCb_Cancel2(u8 taskId)
{
    struct Pokemon *mon;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (IsPcSlot(gPartyMenu.slotId))
    {
        Task_TryCreateSelectionWindow(taskId);
        return;
    }
    mon = &gPlayerParty[gPartyMenu.slotId];
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));
    if (gPartyMenu.menuType != PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
    {
        DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
        DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
    }
    else
    {
        DisplaySelectionWindow(SELECTWINDOW_ITEM);
        CopyItemName(GetMonData(mon, MON_DATA_HELD_ITEM), gStringVar2);
        DisplayPartyMenuStdMessage(PARTY_MSG_ALREADY_HOLDING_ONE);
    }
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_SendMon(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    if (TrySwitchInPokemon() == TRUE)
    {
        Task_ClosePartyMenu(taskId);
    }
    else
    {
        // gStringVar4 below is the error message buffered by TrySwitchInPokemon
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void CursorCb_Enter(u8 taskId)
{
    u8 maxBattlers;
    u8 i;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers; i++)
    {
        if (gSelectedOrderFromParty[i] == 0)
        {
            PlaySE(SE_SELECT);
            gSelectedOrderFromParty[i] = gPartyMenu.slotId + 1;
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            if (i == (maxBattlers - 1))
                MoveCursorToConfirm();
            DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
            return;
        }
    }
    ConvertIntToDecimalStringN(gStringVar1, maxBattlers, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, gText_NoMoreThanVar1Pkmn);
    PlaySE(SE_FAILURE);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void MoveCursorToConfirm(void)
{
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId = PARTY_SIZE;
    AnimatePartySlot(gPartyMenu.slotId, 1);
}

static void CursorCb_NoEntry(u8 taskId)
{
    u8 maxBattlers;
    u8 i, j;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers; i++)
    {
        if (gSelectedOrderFromParty[i] == (gPartyMenu.slotId + 1))
        {
            for (j = i; j < (maxBattlers - 1); j++)
                gSelectedOrderFromParty[j] = gSelectedOrderFromParty[j + 1];
            gSelectedOrderFromParty[j] = 0;
            break;
        }
    }
    DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_ABLE_3, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    for (i = 0; i < (maxBattlers - 1); i++)
    {
        if (gSelectedOrderFromParty[i] != 0)
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gSelectedOrderFromParty[i] - 1], 1);
    }
    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCb_Store(u8 taskId)
{
    PlaySE(SE_SELECT);
    Task_ClosePartyMenu(taskId);
}

// Register mon for the Trading Board in Union Room
static void CursorCb_Register(u8 taskId)
{
    u16 species2 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES_OR_EGG);
    u16 species = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES);
    u8 isModernFatefulEncounter = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MODERN_FATEFUL_ENCOUNTER);

    switch (CanRegisterMonForTradingBoard(*(struct RfuGameCompatibilityData *)GetHostRfuGameData(), species2, species, isModernFatefulEncounter))
    {
    case CANT_REGISTER_MON_NOW:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCantBeTradedNow);
        break;
    case CANT_REGISTER_MON:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCantBeTraded);
        break;
    case CANT_REGISTER_EGG:
        StringExpandPlaceholders(gStringVar4, gText_EggCantBeTradedNow);
        break;
    default:
        PlaySE(SE_SELECT);
        Task_ClosePartyMenu(taskId);
        return;
    }
    PlaySE(SE_FAILURE);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    StringAppend(gStringVar4, gText_PauseUntilPress);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void CursorCb_Trade1(u8 taskId)
{
    u16 species2 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES_OR_EGG);
    u16 species = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES);
    u8 isModernFatefulEncounter = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MODERN_FATEFUL_ENCOUNTER);
    u32 stringId = GetUnionRoomTradeMessageId(*(struct RfuGameCompatibilityData *)GetHostRfuGameData(), gRfuPartnerCompatibilityData, species2, gUnionRoomOfferedSpecies, gUnionRoomRequestedMonType, species, isModernFatefulEncounter);

    if (stringId != UR_TRADE_MSG_NONE)
    {
        StringExpandPlaceholders(gStringVar4, sUnionRoomTradeMessages[stringId - 1]);
        PlaySE(SE_FAILURE);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        StringAppend(gStringVar4, gText_PauseUntilPress);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        PlaySE(SE_SELECT);
        Task_ClosePartyMenu(taskId);
    }
}

// Spin Trade (based on the translation of the Japanese trade prompt)
// Not fully implemented, and normally unreachable because PARTY_MENU_TYPE_SPIN_TRADE is never used
static void CursorCb_Trade2(u8 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    switch (CanSpinTradeMon(gPlayerParty, gPartyMenu.slotId))
    {
    case CANT_TRADE_LAST_MON:
        StringExpandPlaceholders(gStringVar4, gText_OnlyPkmnForBattle);
        break;
    case CANT_TRADE_NATIONAL:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCantBeTradedNow);
        break;
    case CANT_TRADE_EGG_YET:
        StringExpandPlaceholders(gStringVar4, gText_EggCantBeTradedNow);
        break;
    default: // CAN_TRADE_MON
        PlaySE(SE_SELECT);
        GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gJPText_AreYouSureYouWantToSpinTradeMon);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_SpinTradeYesNo;
        return;
    }
    PlaySE(SE_FAILURE);
    StringAppend(gStringVar4, gText_PauseUntilPress);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void Task_SpinTradeYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSpinTradeYesNoInput;
    }
}

// See comment on CursorCb_Trade2. Because no callback is set, selecting YES (0) to spin trade just closes the party menu
static void Task_HandleSpinTradeYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static void CursorCb_FieldMove(u8 taskId)
{
    u8 fieldMove = sPartyMenuInternal->actions[Menu_GetCursorPos()] - MENU_FIELD_MOVES;
    const struct MapHeader *mapHeader;

    PlaySE(SE_SELECT);
    if (gFieldMoveInfo[fieldMove].fieldMoveFunc == NULL)
        return;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (MenuHelpers_IsLinkActive() == TRUE || InUnionRoom() == TRUE)
    {
        if (fieldMove == FIELD_MOVE_MILK_DRINK || fieldMove == FIELD_MOVE_SOFT_BOILED)
            DisplayPartyMenuStdMessage(PARTY_MSG_CANT_USE_HERE);
        else
            DisplayPartyMenuStdMessage(FieldMove_GetPartyMsgID(fieldMove));

        gTasks[taskId].func = Task_CancelAfterAorBPress;
    }
    else
    {
        // All field moves before WATERFALL are HMs.
    if (fieldMove <= FIELD_MOVE_WATERFALL && 
        VarGet(FLAG_BADGE01_GET + fieldMove) != TRUE &&
        fieldMove != FIELD_MOVE_FLY && 
        fieldMove != FIELD_MOVE_FLASH)
        {
            DisplayPartyMenuMessage(gText_CantUseUntilNewBadge, TRUE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        else if (SetUpFieldMove(fieldMove) == TRUE)
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_MILK_DRINK:
            case FIELD_MOVE_SOFT_BOILED:
                ChooseMonForSoftboiled(taskId);
                break;
            case FIELD_MOVE_TELEPORT:
                mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->lastHealLocation.mapGroup, gSaveBlock1Ptr->lastHealLocation.mapNum);
                GetMapNameGeneric(gStringVar1, mapHeader->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, gText_ReturnToHealingSpot);
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            case FIELD_MOVE_DIG:
                mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum);
                GetMapNameGeneric(gStringVar1, mapHeader->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, gText_EscapeFromHere);
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            case FIELD_MOVE_SKETCH:
                gTasks[taskId].func = Task_InitSketchMoveMenu;
                break;
            case FIELD_MOVE_DOODLE:
                gTasks[taskId].func = Task_InitDoodleAbilityMenu;
                break;
            case FIELD_MOVE_FLY:
                gPartyMenu.exitCallback = CB2_OpenFlyMap;
                Task_ClosePartyMenu(taskId);
                break;
            default:
                gPartyMenu.exitCallback = CB2_ReturnToField;
                Task_ClosePartyMenu(taskId);
                break;
            }
        }
        // Cant use Field Move
        else
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_SURF:
                DisplayCantUseSurfMessage();
                break;
            case FIELD_MOVE_FLASH:
                DisplayCantUseFlashMessage();
                break;
            default:
                DisplayPartyMenuStdMessage(FieldMove_GetPartyMsgID(fieldMove));
                break;
            }
            gTasks[taskId].func = Task_CancelAfterAorBPress;
        }
    }
}

static void DisplayFieldMoveExitAreaMessage(u8 taskId)
{
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_FieldMoveExitAreaYesNo;
}

static void Task_FieldMoveExitAreaYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleFieldMoveExitAreaYesNoInput;
    }
}

static void Task_HandleFieldMoveExitAreaYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        if (sPartyMenuInternal->data[0] == FIELD_MOVE_TELEPORT)
        {
            u16 teleportFlag;
            if (TryGetTeleportUsageFlag(GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES), &teleportFlag))
                FlagSet(teleportFlag);
        }
        gPartyMenu.exitCallback = CB2_ReturnToField;
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        gFieldCallback2 = NULL;
        gPostMenuFieldCallback = NULL;
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

bool8 FieldCallback_PrepareFadeInFromMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_FieldMoveWaitForFade, 8);
    if (PlayerHasFollowerNPC())
        CreateTask(Task_HideFollowerNPCForTeleport, 0);

    return TRUE;
}

// Same as above, but removes follower pokemon
bool8 FieldCallback_PrepareFadeInForTeleport(void)
{
    RemoveFollowingPokemon();
    return FieldCallback_PrepareFadeInFromMenu();
}

#define taskState       task->data[0]

enum
{
    FNPC_WALK_INTO_PLAYER,
    FNPC_WAIT_FOR_ANIM_FINISH
};

static void Task_HideFollowerNPCForTeleport(u8 taskId)
{
    struct ObjectEvent *follower = &gObjectEvents[GetFollowerNPCObjectId()];
    struct Task *task;
    task = &gTasks[taskId];
    if (taskState == FNPC_WALK_INTO_PLAYER)
    {
        if (!PlayerHasFollowerNPC())
        {
            DestroyTask(taskId);
        }
        else
        {
            FollowerNPCWalkIntoPlayerForLeaveMap();
            taskState = FNPC_WAIT_FOR_ANIM_FINISH;
        }
    }
    if (taskState == FNPC_WAIT_FOR_ANIM_FINISH)
    {
        if (ObjectEventClearHeldMovementIfFinished(follower))
        {
            FollowerNPCHideForLeaveMap(follower);
            DestroyTask(taskId);
        }
    }
}

#undef taskState

static void Task_FieldMoveWaitForFade(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        gFieldEffectArguments[0] = GetFieldMoveMonSpecies();
        gPostMenuFieldCallback();
        DestroyTask(taskId);
    }
}

static u16 GetFieldMoveMonSpecies(void)
{
    return GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES);
}

static void Task_CancelAfterAorBPress(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
        CursorCb_Cancel1(taskId);
}

static void DisplayCantUseFlashMessage(void)
{
    if (FlagGet(FLAG_SYS_USE_FLASH) == TRUE)
        DisplayPartyMenuStdMessage(PARTY_MSG_ALREADY_IN_USE);
    else
        DisplayPartyMenuStdMessage(PARTY_MSG_CANT_USE_HERE);
}

static void FieldCallback_Surf(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    FieldEffectStart(FLDEFF_USE_SURF);
}

bool32 SetUpFieldMove_Surf(void)
{
    if (!CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_SURF))
        return FALSE;

    if (PartyHasMonWithSurf() == TRUE && IsPlayerFacingSurfableFishableWater() == TRUE)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Surf;
        return TRUE;
    }
    return FALSE;
}

static void DisplayCantUseSurfMessage(void)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        DisplayPartyMenuStdMessage(PARTY_MSG_ALREADY_SURFING);
    else
        DisplayPartyMenuStdMessage(PARTY_MSG_CANT_SURF_HERE);
}

bool32 SetUpFieldMove_Fly(void)
{
    if (!CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE))
        return FALSE;

    if (Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType) == TRUE)
        return TRUE;
    else
        return FALSE;
}

void CB2_ReturnToPartyMenuFromFlyMap(void)
{
    if (VarGet(VAR_TEMP_2) == 1)
    {
        VarSet(VAR_TEMP_2, 0);
        SetMainCallback2(CB2_ReturnToField);
    }
    else
    {
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, KEEP_PARTY_LAYOUT, PARTY_ACTION_CHOOSE_MON, TRUE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldWithOpenMenu);
    }
}

static void FieldCallback_Waterfall(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    FieldEffectStart(FLDEFF_USE_WATERFALL);
}

bool32 SetUpFieldMove_Waterfall(void)
{
    s16 x, y;

    if (!CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_WATERFALL))
        return FALSE;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) == TRUE && IsPlayerSurfingNorth() == TRUE)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Waterfall;
        return TRUE;
    }
    return FALSE;
}

bool32 SetUpFieldMove_RockClimb(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (MetatileBehavior_IsRockClimbable(MapGridGetMetatileBehaviorAt(x, y)))
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_RockClimb;
        return TRUE;
    }

    return FALSE;
}

static void FieldCallback_Dive(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    FieldEffectStart(FLDEFF_USE_DIVE);
}

bool32 SetUpFieldMove_Dive(void)
{
    if (!CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_DIVE))
        return FALSE;

    gFieldEffectArguments[1] = TrySetDiveWarp();
    if (gFieldEffectArguments[1] != 0)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Dive;
        return TRUE;
    }
    return FALSE;
}

bool32 SetUpFieldMove_Sketch(void)
{
    gPartyMenu.task = Task_InitSketchMoveMenu;
    return TRUE;
}

bool32 SetUpFieldMove_Doodle(void)
{
    gPartyMenu.task = Task_InitDoodleAbilityMenu;
    return TRUE;
}

static void CreatePartyMonIconSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 slot)
{
    u16 species2;

    species2 = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    CreatePartyMonIconSpriteParameterized(species2, GetMonData(mon, MON_DATA_PERSONALITY), menuBox, 1);
    UpdatePartyMonHPBar(menuBox->monSpriteId, mon);
    if (GetMonData(mon, MON_DATA_HP) == 0 && species2 != SPECIES_NONE && species2 != SPECIES_EGG)
        MakeMonIconSpriteFainted(&gSprites[menuBox->monSpriteId]);
}

static void CreatePartyMonIconSpriteParameterized(u16 species, u32 pid, struct PartyMenuBox *menuBox, u8 priority)
{
    if (species != SPECIES_NONE)
    {
        menuBox->monSpriteId = CreateMonIcon(species, SpriteCB_MonIcon, menuBox->spriteCoords[0], menuBox->spriteCoords[1], 4, pid);
        gSprites[menuBox->monSpriteId].oam.priority = priority;
    }
}

static void UpdateHPBar(u8 spriteId, u16 hp, u16 maxhp)
{
    switch (GetHPBarLevel(hp, maxhp))
    {
    case HP_BAR_FULL:
        SetPartyHPBarSprite(&gSprites[spriteId], 0);
        break;
    case HP_BAR_GREEN:
        SetPartyHPBarSprite(&gSprites[spriteId], 1);
        break;
    case HP_BAR_YELLOW:
        SetPartyHPBarSprite(&gSprites[spriteId], 2);
        break;
    case HP_BAR_RED:
        SetPartyHPBarSprite(&gSprites[spriteId], 3);
        break;
    default:
        SetPartyHPBarSprite(&gSprites[spriteId], 4);
        break;
    }
}

static void UpdatePartyMonHPBar(u8 spriteId, struct Pokemon *mon)
{
    UpdateHPBar(spriteId, GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
}

static void AnimateSelectedPartyIcon(u8 spriteId, u8 animNum, bool8 isPcSlot)
{
    gSprites[spriteId].data[0] = 0;
    if (animNum == 0)
    {
        if (isPcSlot)
        {
            gSprites[spriteId].x2 = 0;
            gSprites[spriteId].y2 = 0;
        }
        else if (gSprites[spriteId].x == 16)
        {
            gSprites[spriteId].x2 = 0;
            gSprites[spriteId].y2 = -4;
        }
        else
        {
            gSprites[spriteId].x2 = -4;
            gSprites[spriteId].y2 = 0;
        }
        gSprites[spriteId].callback = SpriteCB_UpdatePartyMonIcon;
    }
    else
    {
        gSprites[spriteId].x2 = 0;
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;
    }
}

static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite)
{
    u8 animCmd = UpdateMonIconFrame(sprite);

    if (animCmd != 0)
    {
        if (animCmd & 1) // % 2 also matches
            sprite->y2 = -3;
        else
            sprite->y2 = 1;
    }
}

static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

static void CreatePartyMonHeldItemSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        menuBox->itemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, menuBox->spriteCoords[2], menuBox->spriteCoords[3], 0);
        UpdatePartyMonHeldItemSprite(mon, menuBox);
    }
}

static void CreatePartyMonHeldItemSpriteParameterized(u16 species, u16 item, struct PartyMenuBox *menuBox)
{
    if (species != SPECIES_NONE)
    {
        menuBox->itemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, menuBox->spriteCoords[2], menuBox->spriteCoords[3], 0);
        gSprites[menuBox->itemSpriteId].oam.priority = 0;
        ShowOrHideHeldItemSprite(item, menuBox);
    }
}

static void UpdatePartyMonHeldItemSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    ShowOrHideHeldItemSprite(GetMonData(mon, MON_DATA_HELD_ITEM), menuBox);
}

static void UpdatePartyMonHeldItemSpritePC(struct BoxPokemon *boxMon, struct PartyMenuBox *menuBox)
{
    ShowOrHideHeldItemSprite(GetBoxMonData(boxMon, MON_DATA_HELD_ITEM), menuBox);
}

static void ShowOrHideHeldItemSprite(u16 item, struct PartyMenuBox *menuBox)
{
    if (item == ITEM_NONE)
    {
        gSprites[menuBox->itemSpriteId].invisible = TRUE;
    }
    else
    {
        if (ItemIsMail(item))
            StartSpriteAnim(&gSprites[menuBox->itemSpriteId], 1);
        else
            StartSpriteAnim(&gSprites[menuBox->itemSpriteId], 0);
        gSprites[menuBox->itemSpriteId].invisible = FALSE;
    }
}

void LoadHeldItemIcons(void)
{
    LoadSpriteSheet(&gSpriteSheet_HeldItem);
    LoadSpritePalette(&sSpritePalette_HeldItem);
}

void DrawHeldItemIconsForTrade(u8 *partyCounts, u8 *partySpriteIds, u8 whichParty)
{
    u16 i;
    u16 item;

    switch (whichParty)
    {
    case TRADE_PLAYER:
        for (i = 0; i < partyCounts[TRADE_PLAYER]; i++)
        {
            item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            if (item != ITEM_NONE)
                CreateHeldItemSpriteForTrade(partySpriteIds[i], ItemIsMail(item));
        }
        break;
    case TRADE_PARTNER:
        for (i = 0; i < partyCounts[TRADE_PARTNER]; i++)
        {
            item = GetMonData(&gEnemyParty[i], MON_DATA_HELD_ITEM);
            if (item != ITEM_NONE)
                CreateHeldItemSpriteForTrade(partySpriteIds[i + PARTY_SIZE], ItemIsMail(item));
        }
        break;
    }
}

static void CreateHeldItemSpriteForTrade(u8 spriteId, bool8 isMail)
{
    u8 subpriority = gSprites[spriteId].subpriority;
    u8 newSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 250, 170, subpriority - 1);

    gSprites[newSpriteId].x2 = 4;
    gSprites[newSpriteId].y2 = 10;
    gSprites[newSpriteId].callback = SpriteCB_HeldItem;
    gSprites[newSpriteId].data[7] = spriteId;
    StartSpriteAnim(&gSprites[newSpriteId], isMail);
    gSprites[newSpriteId].callback(&gSprites[newSpriteId]);
}

static void SpriteCB_HeldItem(struct Sprite *sprite)
{
    u8 otherSpriteId = sprite->data[7];

    if (gSprites[otherSpriteId].invisible)
    {
        sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = FALSE;
        sprite->x = gSprites[otherSpriteId].x + gSprites[otherSpriteId].x2;
        sprite->y = gSprites[otherSpriteId].y + gSprites[otherSpriteId].y2;
    }
}

static void CreatePartyMonPokeballSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
        menuBox->pokeballSpriteId = CreateSprite(&sSpriteTemplate_MenuPokeball, menuBox->spriteCoords[6], menuBox->spriteCoords[7], 8);
}

static void CreatePartyMonPokeballSpriteParameterized(u16 species, u8 level, struct PartyMenuBox *menuBox, bool32 isFainted)
{
    if (species != SPECIES_NONE)
    {
        const struct SpriteTemplate *template = &sSpriteTemplate_MenuPokeball;

        if (!isFainted && PartyMonCanEvolve(species, level))
            template = &sSpriteTemplate_MenuPokeballEvo;

        menuBox->pokeballSpriteId = CreateSprite(template, menuBox->spriteCoords[6], menuBox->spriteCoords[7], 8);
        gSprites[menuBox->pokeballSpriteId].oam.priority = 0;
    }
}

// For Cancel when Confirm isnt present
static u8 CreatePokeballButtonSprite(u8 x, u8 y)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_MenuPokeball, x, y, 8);

    gSprites[spriteId].oam.priority = 2;
    return spriteId;
}

// For Confirm and Cancel when both are present
static u8 CreateSmallPokeballButtonSprite(u8 x, u8 y)
{
    return CreateSprite(&sSpriteTemplate_MenuPokeballSmall, x, y, 8);
}

static void PartyMenuStartSpriteAnim(u8 spriteId, u8 animNum)
{
    StartSpriteAnim(&gSprites[spriteId], animNum);
}

// Might explain the large blank section in gPartyMenuPokeballSmall_Gfx
// At the very least this is how the unused anim cmds for sSpriteAnimTable_MenuPokeballSmall were meant to be accessed
static void UNUSED SpriteCB_BounceConfirmCancelButton(u8 spriteId, u8 spriteId2, u8 animNum)
{
    if (animNum == 0)
    {
        StartSpriteAnim(&gSprites[spriteId], 2);
        StartSpriteAnim(&gSprites[spriteId2], 4);
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId2].y2 = 0;
    }
    else
    {
        StartSpriteAnim(&gSprites[spriteId], 3);
        StartSpriteAnim(&gSprites[spriteId2], 5);
        gSprites[spriteId].y2 = -4;
        gSprites[spriteId2].y2 = 4;
    }
}

static void LoadPartyMenuPokeballGfx(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_MenuPokeball);
    LoadCompressedSpriteSheet(&sSpriteSheet_MenuPokeballSmall);
    LoadSpritePalette(&sSpritePalette_MenuPokeball);
    LoadCompressedSpriteSheet(&sSpriteSheet_MenuBasket);
    LoadSpritePalette(&sSpritePalette_MenuBasket);
}

static void CreatePartyMonStatusSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        menuBox->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, menuBox->spriteCoords[4], menuBox->spriteCoords[5], 0);
        SetPartyMonAilmentGfx(mon, menuBox);
    }
}

static void CreatePartyMonStatusSpriteParameterized(u16 species, u8 status, struct PartyMenuBox *menuBox)
{
    if (species != SPECIES_NONE)
    {
        menuBox->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, menuBox->spriteCoords[4], menuBox->spriteCoords[5], 0);
        UpdatePartyMonAilmentGfx(status, menuBox);
        gSprites[menuBox->statusSpriteId].oam.priority = 0;
    }
}

static void SetPartyMonAilmentGfx(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    UpdatePartyMonAilmentGfx(GetMonAilment(mon), menuBox);
}

static void UpdatePartyMonAilmentGfx(u8 status, struct PartyMenuBox *menuBox)
{
    switch (status)
    {
    case AILMENT_NONE:
    case AILMENT_PKRS:
        gSprites[menuBox->statusSpriteId].invisible = TRUE;
        break;
    default:
        StartSpriteAnim(&gSprites[menuBox->statusSpriteId], status - 1);
        gSprites[menuBox->statusSpriteId].invisible = FALSE;
        break;
    }
}

void LoadPartyMenuAilmentGfx(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_StatusIcons);
    LoadSpritePalette(&sSpritePalette_StatusIcons);
}

void CB2_ShowPartyMenuForItemUse(void)
{
    MainCallback callback = CB2_ReturnToBagMenu;
    u8 partyLayout;
    u8 menuType;
    u8 i;
    u8 msgId;
    TaskFunc task;

    if (gPartyMenu.data1 == DATA1_PARTY_MENU_FROM_FIELD)
    {
        callback = CB2_ReturnToField;
        gPartyMenu.data1 = 0;
    }

    if (gMain.inBattle)
    {
        menuType = PARTY_MENU_TYPE_IN_BATTLE;
        partyLayout = GetPartyLayoutFromBattleType();
    }
    else
    {
        menuType = PARTY_MENU_TYPE_FIELD;
        if (!IsInEliteFourArea()
            && (GetItemPocket(gSpecialVar_ItemId) == POCKET_TM_HM
                || CheckIfItemIsTMHMOrEvolutionStone(gSpecialVar_ItemId) == 2
                || GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_AbilityCapsule
                || GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_AbilityPatch
                || GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_Mint))
            partyLayout = PARTY_LAYOUT_SINGLE_PC;
        else
            partyLayout = PARTY_LAYOUT_SINGLE;
    }

    if (GetItemEffectType(gSpecialVar_ItemId) == ITEM_EFFECT_SACRED_ASH)
    {
        gPartyMenu.slotId = 0;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
            {
                gPartyMenu.slotId = i;
                break;
            }
        }
        task = Task_SetSacredAshCB;
        msgId = PARTY_MSG_NONE;
    }
    else
    {
        if (GetItemPocket(gSpecialVar_ItemId) == POCKET_TM_HM)
            msgId = PARTY_MSG_TEACH_WHICH_MON;
        else
            msgId = PARTY_MSG_USE_ON_WHICH_MON;

        task = Task_HandleChooseMonInput;
    }

    InitPartyMenu(menuType, partyLayout, PARTY_ACTION_USE_ITEM, TRUE, msgId, task, callback);
}

static void CB2_ReturnToBagMenu(void)
{
    if (CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE)
        GoToBagMenu(ITEMMENULOCATION_LAST, POCKETS_COUNT, NULL);
    else
        GoToBattlePyramidBagMenu(PYRAMIDBAG_LOC_PREV, gPyramidBagMenuState.exitCallback);
}

static void Task_SetSacredAshCB(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
            sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;
        gItemUseCB(taskId, Task_ClosePartyMenuAfterText); // ItemUseCB_SacredAsh in this case
    }
}

static bool8 IsHPRecoveryItem(u16 item)
{
    const u8 *effect = GetItemEffect(item);

    if (effect == NULL)
        return FALSE;

    if (effect[4] & ITEM4_HEAL_HP)
        return TRUE;
    else
        return FALSE;
}

static void GetMedicineItemEffectMessage(u16 item, u32 statusCured)
{
    switch (GetItemEffectType(item))
    {
    case ITEM_EFFECT_CURE_POISON:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfPoison);
        break;
    case ITEM_EFFECT_CURE_SLEEP:
        StringExpandPlaceholders(gStringVar4, gText_PkmnWokeUp2);
        break;
    case ITEM_EFFECT_CURE_BURN:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBurnHealed);
        break;
    case ITEM_EFFECT_CURE_FREEZE_FROSTBITE:
        if (statusCured & STATUS1_FREEZE)
            StringExpandPlaceholders(gStringVar4, gText_PkmnThawedOut);
        if (statusCured & STATUS1_FROSTBITE)
            StringExpandPlaceholders(gStringVar4, gText_PkmnFrostbiteHealed);
        break;
    case ITEM_EFFECT_CURE_PARALYSIS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfParalysis);
        break;
    case ITEM_EFFECT_CURE_CONFUSION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnSnappedOutOfConfusion);
        break;
    case ITEM_EFFECT_CURE_INFATUATION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnGotOverInfatuation);
        break;
    case ITEM_EFFECT_CURE_ALL_STATUS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBecameHealthy);
        break;
    case ITEM_EFFECT_HP_EV:
        StringCopy(gStringVar2, gText_HP3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_ATK_EV:
        StringCopy(gStringVar2, gText_Attack3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_DEF_EV:
        StringCopy(gStringVar2, gText_Defense3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPEED_EV:
        StringCopy(gStringVar2, gText_Speed2);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPATK_EV:
        StringCopy(gStringVar2, gText_SpAtk3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPDEF_EV:
        StringCopy(gStringVar2, gText_SpDef3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_PP_UP:
    case ITEM_EFFECT_PP_MAX:
        StringExpandPlaceholders(gStringVar4, gText_MovesPPIncreased);
        break;
    case ITEM_EFFECT_HEAL_PP:
        StringExpandPlaceholders(gStringVar4, gText_PPWasRestored);
        break;
    default:
        StringExpandPlaceholders(gStringVar4, gText_WontHaveEffect);
        break;
    }
}

static bool8 NotUsingHPEVItemOnShedinja(struct Pokemon *mon, u16 item)
{
    if (GetItemEffectType(item) == ITEM_EFFECT_HP_EV && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_SHEDINJA)
        return FALSE;
    return TRUE;
}

static bool32 IsItemFlute(u16 item)
{
    if (item == ITEM_BLUE_FLUTE || item == ITEM_RED_FLUTE || item == ITEM_YELLOW_FLUTE)
        return TRUE;
    return FALSE;
}

// Battle scripts called in HandleAction_UseItem
void ItemUseCB_BattleScript(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    if (CannotUseItemsInBattle(gSpecialVar_ItemId, mon))
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
    else
    {
        gBattleStruct->itemPartyIndex[gBattlerInMenuId] = GetPartyIdFromBattleSlot(gPartyMenu.slotId);
        gPartyMenuUseExitCallback = TRUE;
        PlaySE(SE_SELECT);
        if (!IsItemFlute(gSpecialVar_ItemId))
            RemoveBagItem(gSpecialVar_ItemId, 1);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
}

void ItemUseCB_BattleChooseMove(u8 taskId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    DisplayPartyMenuStdMessage(PARTY_MSG_RESTORE_WHICH_MOVE);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

void ItemUseCB_Medicine(u8 taskId, TaskFunc task)
{
    u16 hp = 0;
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = gSpecialVar_ItemId;
    bool8 canHeal, cannotUse;
    u32 oldStatus = GetMonData(mon, MON_DATA_STATUS);

    if (NotUsingHPEVItemOnShedinja(mon, item) == FALSE)
    {
        cannotUse = TRUE;
    }
    else
    {
        canHeal = IsHPRecoveryItem(item);
        if (canHeal == TRUE)
        {
            hp = GetMonData(mon, MON_DATA_HP);
            if (hp == GetMonData(mon, MON_DATA_MAX_HP))
                canHeal = FALSE;
        }
        cannotUse = ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0);
    }

    if (cannotUse != FALSE)
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD)
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        else
            gTasks[taskId].func = task;
        return;
    }
    else
    {
        gPartyMenuUseExitCallback = TRUE;
        if (!IsItemFlute(item))
        {
            PlaySE(SE_USE_ITEM);
            RemoveBagItem(item, 1);
        }
        else
        {
            PlaySE(SE_GLASS_FLUTE);
        }
        SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        if (gSprites[sPartyMenuBoxes[gPartyMenu.slotId].statusSpriteId].invisible)
            DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        if (canHeal == TRUE)
        {
            if (hp == 0)
                AnimatePartySlot(gPartyMenu.slotId, 1);
            PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, GetMonData(mon, MON_DATA_HP) - hp, Task_DisplayHPRestoredMessage);
            ResetHPTaskData(taskId, 0, hp);
            return;
        }
        else
        {
            GetMonNickname(mon, gStringVar1);
            GetMedicineItemEffectMessage(item, oldStatus);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(item, 1))
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            else
                gTasks[taskId].func = task;
        }
    }
}

static struct Pokemon sItemUsePcMon;

static struct Pokemon *GetItemUseTargetMon(u8 slotId)
{
    u8 boxPos;

    if (!IsPcSlot(slotId))
        return &gPlayerParty[slotId];

    boxPos = GetPcSlotBoxPosition(slotId);
    if (boxPos == 0xFF)
        return NULL;

    BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &sItemUsePcMon);
    return &sItemUsePcMon;
}

static void SaveItemUseTargetMon(u8 slotId, struct Pokemon *mon)
{
    u8 boxPos;

    if (!IsPcSlot(slotId))
        return;

    boxPos = GetPcSlotBoxPosition(slotId);
    if (boxPos != 0xFF)
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos] = mon->box;
}

#define tState      data[0]
#define tSpecies    data[1]
#define tAbilityNum data[2]
#define tMonId      data[3]
#define tOldFunc    4

void Task_AbilityCapsule(u8 taskId)
{
    static const u8 askText[] = _("Would you like to change {STR_VAR_1}'s\nability to {STR_VAR_2}?");
    static const u8 doneText[] = _("{STR_VAR_1}'s ability became\n{STR_VAR_2}!{PAUSE_UNTIL_PRESS}");
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (GetSpeciesAbility(tSpecies, 0) == GetSpeciesAbility(tSpecies, 1)
            || GetSpeciesAbility(tSpecies, 1) == 0
            || tAbilityNum > 1
            || !tSpecies)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(GetItemUseTargetMon(tMonId), gStringVar1);
        StringCopy(gStringVar2, gAbilitiesInfo[GetAbilityBySpecies(tSpecies, tAbilityNum)].name);
        StringExpandPlaceholders(gStringVar4, askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrapClearOnChoose())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            ClearStdWindowAndFrameToTransparent(6, 0);
            ClearWindowTilemap(6);
            DisplayPartyMenuStdMessage(5);
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        mon = GetItemUseTargetMon(tMonId);
        SetMonData(mon, MON_DATA_ABILITY_NUM, &tAbilityNum);
        SaveItemUseTargetMon(tMonId, mon);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void ItemUseCB_AbilityCapsule(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon = GetItemUseTargetMon(gPartyMenu.slotId);

    tState = 0;
    tMonId = gPartyMenu.slotId;
    tSpecies = GetMonData(mon, MON_DATA_SPECIES, NULL);
    tAbilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM, NULL) ^ 1;
    SetWordTaskArg(taskId, tOldFunc, (uintptr_t)(gTasks[taskId].func));
    gTasks[taskId].func = Task_AbilityCapsule;
}

void Task_AbilityPatch(u8 taskId)
{
    static const u8 askText[] = _("Would you like to change {STR_VAR_1}'s\nability to {STR_VAR_2}?");
    static const u8 doneText[] = _("{STR_VAR_1}'s ability became\n{STR_VAR_2}!{PAUSE_UNTIL_PRESS}");
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (GetSpeciesAbility(tSpecies, tAbilityNum) == 0
            || !tSpecies
            )
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(GetItemUseTargetMon(tMonId), gStringVar1);
        StringCopy(gStringVar2, gAbilitiesInfo[GetAbilityBySpecies(tSpecies, tAbilityNum)].name);
        StringExpandPlaceholders(gStringVar4, askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrapClearOnChoose())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            ClearStdWindowAndFrameToTransparent(6, 0);
            ClearWindowTilemap(6);
            DisplayPartyMenuStdMessage(5);
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        mon = GetItemUseTargetMon(tMonId);
        SetMonData(mon, MON_DATA_ABILITY_NUM, &tAbilityNum);
        SaveItemUseTargetMon(tMonId, mon);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void ItemUseCB_AbilityPatch(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon = GetItemUseTargetMon(gPartyMenu.slotId);

    tState = 0;
    tMonId = gPartyMenu.slotId;
    tSpecies = GetMonData(mon, MON_DATA_SPECIES, NULL);
    if (GetMonData(mon, MON_DATA_ABILITY_NUM, NULL) == 2)
        tAbilityNum = 0;
    else
        tAbilityNum = 2;
    SetWordTaskArg(taskId, tOldFunc, (uintptr_t)(gTasks[taskId].func));
    gTasks[taskId].func = Task_AbilityPatch;
}

#undef tState
#undef tSpecies
#undef tAbilityNum
#undef tMonId
#undef tOldFunc

#define tState      data[0]
#define tMonId      data[1]
#define tOldNature  data[2]
#define tNewNature  data[3]
#define tOldFunc    4

void Task_Mint(u8 taskId)
{
    static const u8 askText[] = _("It might affect {STR_VAR_1}'s stats.\nAre you sure you want to use it?");
    static const u8 doneText[] = _("{STR_VAR_1}'s stats may have changed due\nto the effects of the {STR_VAR_2}!{PAUSE_UNTIL_PRESS}");
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (tOldNature == tNewNature)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(GetItemUseTargetMon(tMonId), gStringVar1);
        CopyItemName(gSpecialVar_ItemId, gStringVar2);
        StringExpandPlaceholders(gStringVar4, askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrapClearOnChoose())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            ClearStdWindowAndFrameToTransparent(6, 0);
            ClearWindowTilemap(6);
            DisplayPartyMenuStdMessage(5);
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        mon = GetItemUseTargetMon(tMonId);
        SetMonData(mon, MON_DATA_HIDDEN_NATURE, &tNewNature);
        CalculateMonStats(mon);
        SaveItemUseTargetMon(tMonId, mon);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void ItemUseCB_Mint(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;
    struct Pokemon *mon = GetItemUseTargetMon(gPartyMenu.slotId);

    tState = 0;
    tMonId = gPartyMenu.slotId;
    tOldNature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
    tNewNature = GetItemSecondaryId(gSpecialVar_ItemId);
    SetWordTaskArg(taskId, tOldFunc, (uintptr_t)(gTasks[taskId].func));
    gTasks[taskId].func = Task_Mint;
}

#undef tState
#undef tMonId
#undef tOldNature
#undef tNewNature
#undef tOldFunc

static void Task_DisplayHPRestoredMessage(u8 taskId)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringExpandPlaceholders(gStringVar4, gText_PkmnHPRestoredByVar2);
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
    HandleBattleLowHpMusicChange();
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(gSpecialVar_ItemId, 1))
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    else
        gTasks[taskId].func = Task_ClosePartyMenuAfterText;
}

static void Task_ClosePartyMenuAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        if (gPartyMenuUseExitCallback == FALSE)
            sPartyMenuInternal->exitCallback = NULL;
        Task_ClosePartyMenu(taskId);
    }
}

void ItemUseCB_ResetEVs(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = gSpecialVar_ItemId;
    bool8 cannotUseEffect = ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0);

    if (cannotUseEffect)
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
    else
    {
        gPartyMenuUseExitCallback = TRUE;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(item, 1);
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_BasePointsResetToZero);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
}

void ItemUseCB_ReduceEV(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = gSpecialVar_ItemId;
    u8 effectType = GetItemEffectType(item);
    u16 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u16 ev = ItemEffectToMonEv(mon, effectType);
    bool8 cannotUseEffect = ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0);
    u16 newFriendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u16 newEv = ItemEffectToMonEv(mon, effectType);

    if (cannotUseEffect || (friendship == newFriendship && ev == newEv))
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
    else
    {
        gPartyMenuUseExitCallback = TRUE;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(item, 1);
        GetMonNickname(mon, gStringVar1);
        ItemEffectToStatString(effectType, gStringVar2);
        if (friendship != newFriendship)
        {
            if (ev != newEv)
                StringExpandPlaceholders(gStringVar4, gText_PkmnFriendlyBaseVar2Fell);
            else
                StringExpandPlaceholders(gStringVar4, gText_PkmnFriendlyBaseVar2CantFall);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnAdoresBaseVar2Fell);
        }
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
}

static u16 ItemEffectToMonEv(struct Pokemon *mon, u8 effectType)
{
    switch (effectType)
    {
    case ITEM_EFFECT_HP_EV:
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_SHEDINJA)
            return GetMonData(mon, MON_DATA_HP_EV);
        break;
    case ITEM_EFFECT_ATK_EV:
        return GetMonData(mon, MON_DATA_ATK_EV);
    case ITEM_EFFECT_DEF_EV:
        return GetMonData(mon, MON_DATA_DEF_EV);
    case ITEM_EFFECT_SPEED_EV:
        return GetMonData(mon, MON_DATA_SPEED_EV);
    case ITEM_EFFECT_SPATK_EV:
        return GetMonData(mon, MON_DATA_SPATK_EV);
    case ITEM_EFFECT_SPDEF_EV:
        return GetMonData(mon, MON_DATA_SPDEF_EV);
    }
    return 0;
}

static void ItemEffectToStatString(u8 effectType, u8 *dest)
{
    switch (effectType)
    {
    case ITEM_EFFECT_HP_EV:
        StringCopy(dest, gText_HP3);
        break;
    case ITEM_EFFECT_ATK_EV:
        StringCopy(dest, gText_Attack3);
        break;
    case ITEM_EFFECT_DEF_EV:
        StringCopy(dest, gText_Defense3);
        break;
    case ITEM_EFFECT_SPEED_EV:
        StringCopy(dest, gText_Speed2);
        break;
    case ITEM_EFFECT_SPATK_EV:
        StringCopy(dest, gText_SpAtk3);
        break;
    case ITEM_EFFECT_SPDEF_EV:
        StringCopy(dest, gText_SpDef3);
        break;
    }
}

static void ShowMoveSelectWindow(u8 slot)
{
    u8 i;
    u8 moveCount = 0;
    u8 windowId = DisplaySelectionWindow(SELECTWINDOW_MOVES);
    u16 move;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        move = GetMonData(&gPlayerParty[slot], MON_DATA_MOVE1 + i);
        u8 fontId = GetFontIdToFit(GetMoveName(move), FONT_NORMAL, 0, 72);
        AddTextPrinterParameterized(windowId, fontId, GetMoveName(move), 8, (i * 16) + 1, TEXT_SKIP_DRAW, NULL);
        if (move != MOVE_NONE)
            moveCount++;
    }
    InitMenuInUpperLeftCornerNormal(windowId, moveCount, 0);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_HandleWhichMoveInput(u8 taskId)
{
    s8 input = Menu_ProcessInput();

    if (input != MENU_NOTHING_CHOSEN)
    {
        if (input == MENU_B_PRESSED)
        {
            PlaySE(SE_SELECT);
            ReturnToUseOnWhichMon(taskId);
        }
        else
        {
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
            SetSelectedMoveForItem(taskId);
        }
    }
}

void ItemUseCB_PPRecovery(u8 taskId, TaskFunc task)
{
    const u8 *effect = GetItemEffect(gSpecialVar_ItemId);

    if (effect == NULL || !(effect[4] & ITEM4_HEAL_PP_ONE))
    {
        gPartyMenu.data1 = 0;
        TryUseItemOnMove(taskId);
    }
    else
    {
        PlaySE(SE_SELECT);
        DisplayPartyMenuStdMessage(PARTY_MSG_RESTORE_WHICH_MOVE);
        ShowMoveSelectWindow(gPartyMenu.slotId);
        gTasks[taskId].func = Task_HandleWhichMoveInput;
    }
}

static void SetSelectedMoveForItem(u8 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    gPartyMenu.data1 = Menu_GetCursorPos();
    TryUseItemOnMove(taskId);
}

static void ReturnToUseOnWhichMon(u8 taskId)
{
    gTasks[taskId].func = Task_HandleChooseMonInput;
    sPartyMenuInternal->exitCallback = NULL;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuStdMessage(PARTY_MSG_USE_ON_WHICH_MON);
}

static void TryUseItemOnMove(u8 taskId)
{
    struct PartyMenu *ptr = &gPartyMenu;
    struct Pokemon *mon = &gPlayerParty[ptr->slotId];
    // In battle, set appropriate variables to be used in battle script.
    if (gMain.inBattle)
    {
        if (CannotUseItemsInBattle(gSpecialVar_ItemId, mon))
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        else
        {
            gBattleStruct->itemPartyIndex[gBattlerInMenuId] = GetPartyIdFromBattleSlot(gPartyMenu.slotId);
            gBattleStruct->itemMoveIndex[gBattlerInMenuId] = ptr->data1;
            gPartyMenuUseExitCallback = TRUE;
            RemoveBagItem(gSpecialVar_ItemId, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
    }
    // Outside of battle, only PP items are used on moves.
    else
    {
        u16 move = MOVE_NONE;
        s16 *moveSlot = &gPartyMenu.data1;
        u16 item = gSpecialVar_ItemId;

        if (ExecuteTableBasedItemEffect(mon, item, ptr->slotId, *moveSlot))
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        else
        {
            gPartyMenuUseExitCallback = TRUE;
            PlaySE(SE_USE_ITEM);
            RemoveBagItem(item, 1);
            move = GetMonData(mon, MON_DATA_MOVE1 + *moveSlot);
            StringCopy(gStringVar1, GetMoveName(move));
            GetMedicineItemEffectMessage(item, 0);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
    }
}

void ItemUseCB_PPUp(u8 taskId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    DisplayPartyMenuStdMessage(PARTY_MSG_BOOST_PP_WHICH_MOVE);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

u16 ItemIdToBattleMoveId(u16 item)
{
    return (GetItemPocket(item) == POCKET_TM_HM) ? GetItemTMHMMoveId(item) : MOVE_NONE;
}

bool8 MonKnowsMove(struct Pokemon *mon, u16 move)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

bool8 PlayerHasMove(u16 move)
{
    u16 item;
    switch (move)
    {
    case MOVE_SECRET_POWER:
        item = ITEM_TM43;
        break;
    case MOVE_CUT:
        item = ITEM_HM01;
        break;
    case MOVE_FLY:
        item = ITEM_HM02;
        break;
    case MOVE_SURF:
        item = ITEM_HM03;
        break;
    case MOVE_STRENGTH:
        item = ITEM_HM04;
        break;
    case MOVE_FLASH:
        item = ITEM_HM05;
        break;
    case MOVE_ROCK_SMASH:
        item = ITEM_HM06;
        break;
    case MOVE_WATERFALL:
        item = ITEM_HM07;
        break;
    case MOVE_DIVE:
        item = ITEM_HM08;
        break;
    default:
        return FALSE;
        break;
    }
    return CheckBagHasItem(item, 1);
}

bool8 BoxMonKnowsMove(struct BoxPokemon *boxMon, u16 move)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetBoxMonData(boxMon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

static void DisplayLearnMoveMessage(const u8 *str)
{
    StringExpandPlaceholders(gStringVar4, str);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayLearnMoveMessageAndClose(u8 taskId, const u8 *str)
{
    DisplayLearnMoveMessage(str);
    gTasks[taskId].func = Task_ClosePartyMenuAfterText;
}

// move[1] doesn't use constants cause I don't know if it's actually a move ID storage

static bool8 sTMDidSwap;
static u8 sTMOriginalBoxPos;
static u8 sTMSwapPartySlot;
static u8 sTMOriginalSlotId;
static struct Pokemon sTMSwappedPartyMon;
static MainCallback sTMOriginalExitCallback;
static bool8 sTMMoveAlreadyReplaced;
static u8 sTMNickname[POKEMON_NAME_LENGTH + 1];

static void TM_DoSwapBack(void)
{
    if (sTMDidSwap)
    {
        struct BoxPokemon monBox = gPlayerParty[sTMSwapPartySlot].box;
        gPlayerParty[sTMSwapPartySlot] = sTMSwappedPartyMon;
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][sTMOriginalBoxPos] = monBox;
        sTMDidSwap = FALSE;
        gPartyMenu.slotId = sTMOriginalSlotId;
        RefreshPartyMenuBoxAfterSwitch(sTMSwapPartySlot);
        for (u8 i = PARTY_PC_SLOT_START; i < PARTY_PC_SLOT_START + PARTY_PC_SLOT_COUNT; i++)
            RefreshPartyMenuBoxAfterSwitch(i);
    }
}

static void TM_DoSwapBackNoRefresh(void)
{
    if (sTMDidSwap)
    {
        struct BoxPokemon monBox = gPlayerParty[sTMSwapPartySlot].box;
        gPlayerParty[sTMSwapPartySlot] = sTMSwappedPartyMon;
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][sTMOriginalBoxPos] = monBox;
        sTMDidSwap = FALSE;
        gPartyMenu.slotId = sTMOriginalSlotId;
    }
}

static void TM_SwapBackAndReturn(void)
{
    if (sTMDidSwap)
    {
        struct BoxPokemon monBox = gPlayerParty[sTMSwapPartySlot].box;
        gPlayerParty[sTMSwapPartySlot] = sTMSwappedPartyMon;
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][sTMOriginalBoxPos] = monBox;
        sTMDidSwap = FALSE;
        gPartyMenu.slotId = sTMOriginalSlotId;
    }
    sTMOriginalExitCallback();
}

static bool8 TM_WithdrawPcMon(void)
{
    sTMDidSwap = FALSE;
    sTMMoveAlreadyReplaced = FALSE;

    if (!IsPcSlot(gPartyMenu.slotId))
        return TRUE;

    sTMOriginalSlotId = gPartyMenu.slotId;

    u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    if (boxPos == 0xFF)
        return FALSE;

    u8 partySlot = GetFirstEmptyPartySlot();
    if (partySlot >= PARTY_SIZE)
    {
        partySlot = PARTY_SIZE - 1;
        sTMSwappedPartyMon = gPlayerParty[partySlot];
        BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &gPlayerParty[partySlot]);
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos] = sTMSwappedPartyMon.box;
    }
    else
    {
        BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &gPlayerParty[partySlot]);
        ZeroBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos]);
    }
    CalculatePlayerPartyCount();
    gPartyMenu.slotId = partySlot;
    sTMOriginalBoxPos = boxPos;
    sTMSwapPartySlot = partySlot;
    sTMDidSwap = TRUE;

    if (gPartyMenu.exitCallback != TM_SwapBackAndReturn)
        sTMOriginalExitCallback = gPartyMenu.exitCallback;
    gPartyMenu.exitCallback = TM_SwapBackAndReturn;
    return TRUE;
}

void ItemUseCB_TMHM(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon;
    u16 item = gSpecialVar_ItemId;
    u16 move = ItemIdToBattleMoveId(item);

    gPartyMenu.data1 = move;
    gPartyMenu.learnMoveState = 0;

    if (!TM_WithdrawPcMon())
    {
        DisplayLearnMoveMessageAndClose(taskId, gText_PkmnCantLearnMove);
        return;
    }

    PlaySE(SE_SELECT);
    mon = &gPlayerParty[gPartyMenu.slotId];

    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetMoveName(move));

    switch (CanTeachMove(mon, move))
    {
    case CANNOT_LEARN_MOVE_IS_EGG:
    case CANNOT_LEARN_MOVE:
        DisplayLearnMoveMessageAndClose(taskId, gText_PkmnCantLearnMove);
        return;
    case ALREADY_KNOWS_MOVE:
        DisplayLearnMoveMessageAndClose(taskId, gText_PkmnAlreadyKnows);
        return;
    }

    if (GiveMoveToMon(mon, move) != MON_HAS_MAX_MOVES)
    {
        gTasks[taskId].func = Task_LearnedMove;
    }
    else
    {
        DisplayLearnMoveMessage(gText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
    }
}

static void Task_LearnedMove(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    s16 *move = &gPartyMenu.data1;
    u16 item = gSpecialVar_ItemId;

    if (move[1] == 0)
    {
        if (!sTMDidSwap)
            AdjustFriendship(mon, FRIENDSHIP_EVENT_LEARN_TMHM);
        if (!GetItemImportance(item) && item != ITEM_ROTOM_CATALOG)
            RemoveBagItem(item, 1);
    }
    if (sTMMoveAlreadyReplaced)
    {
        StringCopy(gStringVar1, sTMNickname);
        sTMMoveAlreadyReplaced = FALSE;
    }
    else
    {
        GetMonNickname(mon, gStringVar1);
    }
    StringCopy(gStringVar2, GetMoveName(move[0]));
    StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
    TM_DoSwapBack();
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

static void Task_DoLearnedMoveFanfareAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].func = Task_LearnNextMoveOrClosePartyMenu;
    }
}

static void Task_LearnNextMoveOrClosePartyMenu(u8 taskId)
{
    if (IsFanfareTaskInactive() && ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON))))
    {
        if (gPartyMenu.learnMoveState == 1)
        {
            Task_TryLearningNextMove(taskId);
        }
        else
        {
            if (gPartyMenu.learnMoveState == 2) // never occurs
                gSpecialVar_Result = TRUE;
            Task_ClosePartyMenu(taskId);
        }
    }
}

static void Task_ReplaceMoveYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleReplaceMoveYesNoInput;
    }
}

static void Task_HandleReplaceMoveYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        DisplayPartyMenuMessage(gText_WhichMoveToForget, TRUE);
        gTasks[taskId].func = Task_ShowSummaryScreenToForgetMove;
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        if (gPartyMenu.learnMoveState == 0)
        {
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
            StringExpandPlaceholders(gStringVar4, gText_MoveNotLearned);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        else
        {
            Task_TryLearningNextMoveAfterText(taskId);
        }
        break;
    }
}

static void Task_ShowSummaryScreenToForgetMove(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        sPartyMenuInternal->exitCallback = CB2_ShowSummaryScreenToForgetMove;
        Task_ClosePartyMenu(taskId);
    }
}

static void CB2_ShowSummaryScreenToForgetMove(void)
{
    ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.slotId, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuWhileLearningMove, gPartyMenu.data1);
}

static void CB2_ReturnToPartyMenuWhileLearningMove(void)
{
    bool8 returnToPartyMenuAfterEvo = sReturnToPartyMenuAfterEvo;

    if (sFinalLevel != 0)
        SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_LEVEL, &sFinalLevel); // to avoid displaying incorrect level

    if (sTMDidSwap)
    {
        GetMonNickname(&gPlayerParty[gPartyMenu.slotId], sTMNickname);
        if (GetMoveSlotToReplace() != MAX_MON_MOVES)
        {
            RemoveMonPPBonus(&gPlayerParty[gPartyMenu.slotId], GetMoveSlotToReplace());
            SetMonMoveSlot(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.data1, GetMoveSlotToReplace());
            sTMMoveAlreadyReplaced = TRUE;
        }
        TM_DoSwapBackNoRefresh();
    }

    if (GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_RareCandy && gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(gSpecialVar_ItemId, 1) && !returnToPartyMenuAfterEvo)
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, KEEP_PARTY_LAYOUT, PARTY_ACTION_USE_ITEM, TRUE, PARTY_MSG_NONE, Task_ReturnToPartyMenuWhileLearningMove, gPartyMenu.exitCallback);
    else
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, KEEP_PARTY_LAYOUT, PARTY_ACTION_CHOOSE_MON, TRUE, PARTY_MSG_NONE, Task_ReturnToPartyMenuWhileLearningMove, gPartyMenu.exitCallback);

    sReturnToPartyMenuAfterEvo = returnToPartyMenuAfterEvo;
}

static void Task_ReturnToPartyMenuWhileLearningMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sTMMoveAlreadyReplaced)
        {
            Task_LearnedMove(taskId);
        }
        else if (GetMoveSlotToReplace() != MAX_MON_MOVES)
            DisplayPartyMenuForgotMoveMessage(taskId);
        else
        {
            TM_DoSwapBack();
            StopLearningMovePrompt(taskId);
        }
    }
}

static void DisplayPartyMenuForgotMoveMessage(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 move = GetMonData(mon, MON_DATA_MOVE1 + GetMoveSlotToReplace());

    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetMoveName(move));
    // DisplayLearnMoveMessage(gText_12PoofForgotMove);
    gTasks[taskId].func = Task_PartyMenuReplaceMove;
}

static void Task_PartyMenuReplaceMove(u8 taskId)
{
    struct Pokemon *mon;
    u16 move;

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
        RemoveMonPPBonus(mon, GetMoveSlotToReplace());
        move = gPartyMenu.data1;
        SetMonMoveSlot(mon, move, GetMoveSlotToReplace());
        Task_LearnedMove(taskId);
    }
}

static void StopLearningMovePrompt(u8 taskId)
{
    if (P_ASK_MOVE_CONFIRMATION == FALSE)
    {
        struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
        GetMonNickname(mon, gStringVar1);
    }

    StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
    StringExpandPlaceholders(gStringVar4, (P_ASK_MOVE_CONFIRMATION) ? gText_StopLearningMove2 : gText_MoveNotLearned);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = (P_ASK_MOVE_CONFIRMATION) ? Task_StopLearningMoveYesNo : Task_HandleStopLearningMove;
}

static void Task_HandleStopLearningMove(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        if (gPartyMenu.learnMoveState == 1)
            gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
        else
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
    }
}

static void Task_StopLearningMoveYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleStopLearningMoveYesNoInput;
    }
}

static void Task_HandleStopLearningMoveYesNoInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        if (IsPcSlot(gPartyMenu.slotId))
            StringCopy(gStringVar1, sTMNickname);
        else
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
        StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
        StringExpandPlaceholders(gStringVar4, gText_MoveNotLearned);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        if (gPartyMenu.learnMoveState == 1)
        {
            gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
        }
        else
        {
            if (gPartyMenu.learnMoveState == 2) // never occurs
                gSpecialVar_Result = FALSE;
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        TM_WithdrawPcMon();
        GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
        StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
        DisplayLearnMoveMessage(gText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
        break;
    }
}

static void Task_TryLearningNextMoveAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
        Task_TryLearningNextMove(taskId);
}

static void UNUSED DisplayExpPoints(u8 taskId, TaskFunc task, u8 holdEffectParam)
{
    PlaySE(SE_USE_ITEM);
    ConvertIntToDecimalStringN(gStringVar2, sExpCandyExperienceTable[holdEffectParam], STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, gText_PkmnGainedExp);
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = task;
}

static void Task_WaitForAButtonPressAfterMessage(u8 taskId)
{
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT); // Optional: play a sound
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
}

void ItemUseCB_RareCandy(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    struct PartyMenuInternal *ptr = sPartyMenuInternal;
    s16 *arrayPtr = ptr->data; // array for storing pre-levelup stats
    bool8 cannotUseEffect; // TRUE if the item cannot be used
    int i = 0; // loop counter
    bool8 learnedNewMove = FALSE;
    bool8 canEvolve = FALSE;
    u16 learnMove;
    gTasks[taskId].data[15] = (u32)task;
    gTasks[taskId].data[0] = MOVE_NONE; // Clear stale scratch value (PC-swap/withdraw tasks leave 1 here)
    u16 targetSpecies;
    bool32 canStopEvo = TRUE;
    bool8 fromFieldMove = gIsFromFieldMove; // Store gIsFromFieldMove before it's reset

    if (GetMonData(mon, MON_DATA_SKY_RIBBON, NULL))
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD)
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        else
            gTasks[taskId].func = task;
        return;
    }

    if (GetMonData(mon, MON_DATA_HP) == 0)
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD)
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        else
            gTasks[taskId].func = task;
        return;
    }

    for (; i < 25 && !learnedNewMove && !canEvolve; i++)
    {
        if (!(B_RARE_CANDY_CAP && GetMonData(mon, MON_DATA_LEVEL) >= GetCurrentLevelCap()) || fromFieldMove)
        {
            BufferMonStatsToTaskData(mon, arrayPtr);
            cannotUseEffect = ExecuteTableBasedItemEffect(mon, gSpecialVar_ItemId, gPartyMenu.slotId, 0);
            BufferMonStatsToTaskData(mon, &ptr->data[NUM_STATS]);

            // Check if a new move is learned
            learnMove = MonTryLearningNewMove(mon, TRUE);
            if (learnMove != 0)  // If a move is learned (not 0 = no move to learn)
            {
                learnedNewMove = TRUE;
                // Store the move if it was given to an open slot,
                // so Task_TryLearnNewMoves can display the message.
                // (MON_ALREADY_KNOWS_MOVE and MON_HAS_MAX_MOVES are
                // handled separately and don't need the stored move.)
                if (learnMove != MON_ALREADY_KNOWS_MOVE && learnMove != MON_HAS_MAX_MOVES)
                    gTasks[taskId].data[0] = learnMove;
            }

            // Check if the Pokémon can evolve
            targetSpecies = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, SPECIES_NONE, &canStopEvo, CHECK_EVO);
            if (targetSpecies != SPECIES_NONE && !GetMonData(mon, MON_DATA_NO_EVOLUTION))  // If the Pokémon can evolve and "No Evolution" isn't set
            {
                canEvolve = TRUE;
            }

            // Update display info after Rare Candy use
            UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);

            // Schedule background tilemap copy after display update
            ScheduleBgCopyTilemapToVram(2);
        }
        else
        {
            cannotUseEffect = TRUE;
        }

        if (cannotUseEffect)
        {
            gPartyMenuUseExitCallback = FALSE;
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_LevelCapReached);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_WaitForAButtonPressAfterMessage;
            break;
        }
        else
        {
            gPartyMenuUseExitCallback = TRUE;
            PlaySE(SE_SELECT);

            // If a move was learned or evolution can happen, handle it
            if (learnedNewMove)
            {
                gIsFromFieldMove = FALSE;
                gTasks[taskId].func = Task_TryLearnNewMoves;
            }
            else if (canEvolve)
            {
                gIsFromFieldMove = FALSE;
                gTasks[taskId].func = PartyMenuTryEvolution;
            }
            else
            {
                if (fromFieldMove) //cleanup milk drink
                {
                gIsFromFieldMove = FALSE;
                    gPartyMenu.action = 0;
                    for (i = 0; i < PARTY_SIZE; i++)
                        {
                            AnimatePartySlot(i, (i == gPartyMenu.slotId));
                        }
                    ClearStdWindowAndFrameToTransparent(6, FALSE);
                    ClearWindowTilemap(6);
                    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
                    gTasks[taskId].func = Task_HandleChooseMonInput;
                break; // Exit loop after one iteration if fromFieldMove is TRUE
                }
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            }
        }
    }
}

static void UpdateMonDisplayInfoAfterRareCandy(u8 slot, struct Pokemon *mon)
{
    SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[slot]);

    if (gSprites[sPartyMenuBoxes[slot].statusSpriteId].invisible)
    {
        DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[slot], 1);
    }
    DisplayPartyPokemonHPCheck(mon, &sPartyMenuBoxes[slot], 1);
    DisplayPartyPokemonMaxHPCheck(mon, &sPartyMenuBoxes[slot], 1);
    DisplayPartyPokemonHPBarCheck(mon, &sPartyMenuBoxes[slot]);
    UpdatePartyMonHPBar(sPartyMenuBoxes[slot].monSpriteId, mon);
    AnimatePartySlot(slot, 1);

    // Schedule background update only after display info update
    ScheduleBgCopyTilemapToVram(0);  // Update background layer 0
}

static void Task_TryLearnNewMoves(u8 taskId)
{
    u16 learnMove;
    u16 alreadyLearnedMove = gTasks[taskId].data[0];
    gPartyMenu.learnMoveState = 1;

    if (alreadyLearnedMove != MOVE_NONE)
    {
        gTasks[taskId].data[0] = MOVE_NONE;
        DisplayMonLearnedMove(taskId, alreadyLearnedMove);
        return;
    }

    learnMove = MonTryLearningNewMove(&gPlayerParty[gPartyMenu.slotId], TRUE);
    switch (learnMove)
    {
    case 0: // No moves to learn
        PartyMenuTryEvolution(taskId);
        break;
    case MON_HAS_MAX_MOVES:
        DisplayMonNeedsToReplaceMove(taskId);
        break;
    case MON_ALREADY_KNOWS_MOVE:
        gTasks[taskId].func = Task_TryLearningNextMove;
        break;
    default:
        DisplayMonLearnedMove(taskId, learnMove);
        break;
    }
}

static void Task_TryLearningNextMove(u8 taskId)
{
    u16 result = MonTryLearningNewMove(&gPlayerParty[gPartyMenu.slotId], FALSE);

    switch (result)
    {
    case 0: // No moves to learn
        PartyMenuTryEvolution(taskId);
        break;
    case MON_HAS_MAX_MOVES:
        DisplayMonNeedsToReplaceMove(taskId);
        break;
    case MON_ALREADY_KNOWS_MOVE:
        return;
    default:
        DisplayMonLearnedMove(taskId, result);
        break;
    }
}

static void PartyMenuTryEvolution(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    bool32 canStopEvo = TRUE;

    u32 targetSpecies = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, SPECIES_NONE, &canStopEvo, DO_EVO);


    if (targetSpecies != SPECIES_NONE && !GetMonData(mon, MON_DATA_NO_EVOLUTION))
    {
        MainCallback afterEvo = sReturnToPartyMenuAfterEvo ? CB2_ReturnToPartyMenuFromFlyMap : gPartyMenu.exitCallback;
        sReturnToPartyMenuAfterEvo = FALSE;
        GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, DO_EVO);
        FreePartyPointers();
        gCB2_AfterEvolution = afterEvo;
        BeginEvolutionScene(mon, targetSpecies, canStopEvo, gPartyMenu.slotId);
        DestroyTask(taskId);
    }
    else
    {
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}
static void DisplayMonNeedsToReplaceMove(u8 taskId)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringCopy(gStringVar2, GetMoveName(gMoveToLearn));
    StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gPartyMenu.data1 = gMoveToLearn;
    gTasks[taskId].func = Task_ReplaceMoveYesNo;
}

static void DisplayMonLearnedMove(u8 taskId, u16 move)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringCopy(gStringVar2, GetMoveName(move));
    StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gPartyMenu.data1 = move;
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

static void BufferMonStatsToTaskData(struct Pokemon *mon, s16 *data)
{
    data[0] = GetMonData(mon, MON_DATA_MAX_HP);
    data[1] = GetMonData(mon, MON_DATA_ATK);
    data[2] = GetMonData(mon, MON_DATA_DEF);
    data[4] = GetMonData(mon, MON_DATA_SPATK);
    data[5] = GetMonData(mon, MON_DATA_SPDEF);
    data[3] = GetMonData(mon, MON_DATA_SPEED);
}

#define tState        data[0]
#define tMonId        data[1]
#define tDynamaxLevel data[2]
#define tOldFunc      4

void Task_DynamaxCandy(u8 taskId)
{
    static const u8 doneText[] = _("{STR_VAR_1}'s Dynamax Level\nincreased by 1!{PAUSE_UNTIL_PRESS}");
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (tDynamaxLevel == MAX_DYNAMAX_LEVEL)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(&gPlayerParty[tMonId], gStringVar1);
        CopyItemName(gSpecialVar_ItemId, gStringVar2);
        tState++;
        break;
    case 1:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 2:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 3:
        tDynamaxLevel++;
        SetMonData(&gPlayerParty[tMonId], MON_DATA_DYNAMAX_LEVEL, &tDynamaxLevel);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void ItemUseCB_DynamaxCandy(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;

    tState = 0;
    tMonId = gPartyMenu.slotId;
    tDynamaxLevel = GetMonData(&gPlayerParty[tMonId], MON_DATA_DYNAMAX_LEVEL);
    SetWordTaskArg(taskId, tOldFunc, (uintptr_t)(gTasks[taskId].func));
    gTasks[taskId].func = Task_DynamaxCandy;
}

#undef tState
#undef tMonId
#undef tDynamaxLevel
#undef tOldFunc

#define tUsedOnSlot   data[0]
#define tHadEffect    data[1]
#define tLastSlotUsed data[2]

void ItemUseCB_SacredAsh(u8 taskId, TaskFunc task)
{
    sPartyMenuInternal->tUsedOnSlot = FALSE;
    sPartyMenuInternal->tHadEffect = FALSE;
    sPartyMenuInternal->tLastSlotUsed = gPartyMenu.slotId;
    UseSacredAsh(taskId);
}

static void UseSacredAsh(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 hp;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
    {
        gTasks[taskId].func = Task_SacredAshLoop;
        return;
    }

    hp = GetMonData(mon, MON_DATA_HP);
    if (ExecuteTableBasedItemEffect(mon, gSpecialVar_ItemId, gPartyMenu.slotId, 0))
    {
        gTasks[taskId].func = Task_SacredAshLoop;
        return;
    }

    PlaySE(SE_USE_ITEM);
    SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
    if (gSprites[sPartyMenuBoxes[gPartyMenu.slotId].statusSpriteId].invisible)
        DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    AnimatePartySlot(sPartyMenuInternal->tLastSlotUsed, 0);
    AnimatePartySlot(gPartyMenu.slotId, 1);
    PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, GetMonData(mon, MON_DATA_HP) - hp, Task_SacredAshDisplayHPRestored);
    ResetHPTaskData(taskId, 0, hp);
    sPartyMenuInternal->tUsedOnSlot = TRUE;
    sPartyMenuInternal->tHadEffect = TRUE;
}

static void Task_SacredAshLoop(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        if (sPartyMenuInternal->tUsedOnSlot == TRUE)
        {
            sPartyMenuInternal->tUsedOnSlot = FALSE;
            sPartyMenuInternal->tLastSlotUsed = gPartyMenu.slotId;
        }
        if (++(gPartyMenu.slotId) == PARTY_SIZE)
        {
            if (sPartyMenuInternal->tHadEffect == FALSE)
            {
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
                ScheduleBgCopyTilemapToVram(2);
            }
            else
            {
                gPartyMenuUseExitCallback = TRUE;
                RemoveBagItem(gSpecialVar_ItemId, 1);
            }
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            gPartyMenu.slotId = 0;
        }
        else
        {
            UseSacredAsh(taskId);
        }
    }
}

static void Task_SacredAshDisplayHPRestored(u8 taskId)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringExpandPlaceholders(gStringVar4, gText_PkmnHPRestoredByVar2);
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_SacredAshLoop;
}

#undef tUsedOnSlot
#undef tHadEffect
#undef tLastSlotUsed

static bool8 sEvoStoneDidSwap;
static u8 sEvoStoneOriginalBoxPos;
static u8 sEvoStoneSwapPartySlot;
static u8 sEvoStoneOriginalSlotId;
static struct Pokemon sEvoStoneOriginalPartyMon;
static MainCallback sEvoStoneOriginalExitCallback;

// Swaps a Pokemon withdrawn from a PC slot back into Box 1.
static void EvoStone_DoSwapBack(void)
{
    if (sEvoStoneDidSwap)
    {
        struct BoxPokemon monBox = gPlayerParty[sEvoStoneSwapPartySlot].box;
        gPlayerParty[sEvoStoneSwapPartySlot] = sEvoStoneOriginalPartyMon;
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][sEvoStoneOriginalBoxPos] = monBox;
        sEvoStoneDidSwap = FALSE;
        gPartyMenu.slotId = sEvoStoneOriginalSlotId;
    }
}

// Temporarily withdraws the Pokemon selected from a PC slot into the party so it
// can be acted upon, swapping it with the last party member if the party is full.
// Returns TRUE if the slot wasn't a PC slot or the withdrawal succeeded.
static bool8 EvoStone_WithdrawPcMon(void)
{
    u8 partySlot;
    u8 boxPos;

    sEvoStoneDidSwap = FALSE;

    if (!IsPcSlot(gPartyMenu.slotId))
        return TRUE;

    sEvoStoneOriginalSlotId = gPartyMenu.slotId;

    boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    if (boxPos == 0xFF)
        return FALSE;

    partySlot = GetFirstEmptyPartySlot();
    if (partySlot >= PARTY_SIZE)
    {
        partySlot = PARTY_SIZE - 1;
        sEvoStoneOriginalPartyMon = gPlayerParty[partySlot];
        BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &gPlayerParty[partySlot]);
        gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos] = sEvoStoneOriginalPartyMon.box;
    }
    else
    {
        sEvoStoneOriginalPartyMon = gPlayerParty[partySlot];
        BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &gPlayerParty[partySlot]);
        ZeroBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos]);
    }
    CalculatePlayerPartyCount();
    gPartyMenu.slotId = partySlot;
    sEvoStoneOriginalBoxPos = boxPos;
    sEvoStoneSwapPartySlot = partySlot;
    sEvoStoneDidSwap = TRUE;
    return TRUE;
}

// CB2 run after the evolution scene of a Pokemon withdrawn from a PC slot: swaps
// the evolved Pokemon back into the PC and returns to where the item was used.
static void EvoStone_SwapBackAndReturn(void)
{
    EvoStone_DoSwapBack();
    if (sEvoStoneOriginalExitCallback != NULL)
        sEvoStoneOriginalExitCallback();
    else
        CB2_ReturnToBagMenu();
}

void ItemUseCB_EvolutionStone(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon;
    struct Pokemon tempMon;
    u16 item = gSpecialVar_ItemId;
    bool32 canStopEvo = TRUE;
    u16 targetSpecies;

    if (IsPcSlot(gPartyMenu.slotId))
    {
        u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
        if (boxPos == 0xFF)
        {
            PlaySE(SE_SELECT);
            gPartyMenuUseExitCallback = FALSE;
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = task;
            return;
        }
        BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &tempMon);
        mon = &tempMon;
    }
    else
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
    }

    gCB2_AfterEvolution = gPartyMenu.exitCallback;

    if (GetMonData(mon, MON_DATA_HP) == 0)
    {
        PlaySE(SE_SELECT);
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
        return;
    }

    targetSpecies = GetEvolutionTargetSpecies(mon, EVO_MODE_ITEM_CHECK, item, NULL, &canStopEvo, CHECK_EVO);

    if (targetSpecies != SPECIES_NONE)
    {
        if (IsPcSlot(gPartyMenu.slotId))
        {
            if (!EvoStone_WithdrawPcMon())
            {
                PlaySE(SE_SELECT);
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = task;
                return;
            }
            sEvoStoneOriginalExitCallback = gPartyMenu.exitCallback;
            gCB2_AfterEvolution = EvoStone_SwapBackAndReturn;
        }

        PlaySE(SE_USE_ITEM);
        if (GetItemPocket(item) != POCKET_KEY_ITEMS)
            RemoveBagItem(item, 1);
        mon = &gPlayerParty[gPartyMenu.slotId];
        GetEvolutionTargetSpecies(mon, EVO_MODE_ITEM_USE, item, NULL, &canStopEvo, DO_EVO);
        FreePartyPointers();
        BeginEvolutionScene(mon, targetSpecies, canStopEvo, gPartyMenu.slotId);
        DestroyTask(taskId);
    }
    else
    {
        PlaySE(SE_SELECT);
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
}

#define FUSE_MON        1
#define UNFUSE_MON      2
#define SECOND_FUSE_MON 3

#define tState          data[0]
#define tTargetSpecies  data[1]
#define tAnimWait       data[2]
#define tNextFunc       3
#define tRotomCatalog   data[5]

#define fusionType           data[6]
#define firstFusion          data[7]
#define firstFusionSlot      data[8]
#define fusionResult         data[9]
#define secondFusionSlot     data[10]
#define unfuseSecondMon      data[11]
#define moveToLearn          data[12]
#define tExtraMoveHandling   data[13]
#define forgetMove           data[14]
#define storageIndex         data[15]

static void Task_TryItemUseFusionChange(u8 taskId);
static void SpriteCB_FormChangeIconMosaic(struct Sprite *sprite);

u8 IsFusionMon(u16 species)
{
    u16 i;
    const struct Fusion *itemFusion = gFusionTablePointers[species];
    if (itemFusion == NULL)
        return FALSE;
    for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++)
    {
        if (itemFusion[i].fusingIntoMon == species)
            return UNFUSE_MON;
        else if (itemFusion[i].targetSpecies1 == species)
            return FUSE_MON;
        else if (itemFusion[i].targetSpecies2 == species)
            return SECOND_FUSE_MON;
    }
    return FALSE;
}

void FormChangeTeachMove(u8 taskId, u32 move, u32 slot)
{
    struct Pokemon *mon;

    gPartyMenu.data1 = move;
    gPartyMenu.learnMoveState = 0;

    PlaySE(SE_SELECT);
    mon = &gPlayerParty[slot];
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetMoveName(move));

    if (GiveMoveToMon(mon, move) != MON_HAS_MAX_MOVES)
    {
        gTasks[taskId].func = Task_LearnedMove;
    }
    else
    {
        DisplayLearnMoveMessage(gText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
    }
}

void DeleteMove(struct Pokemon *mon, u32 move)
{
    struct BoxPokemon *boxMon = &mon->box;
    u32 i, j;

    if (move != MOVE_NONE)
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            u32 existingMove = GetBoxMonData(boxMon, MON_DATA_MOVE1 + i, NULL);
            if (existingMove == move)
            {
                SetMonMoveSlot(mon, MOVE_NONE, i);
                RemoveMonPPBonus(mon, i);
                for (j = i; j < MAX_MON_MOVES - 1; j++)
                    ShiftMoveSlot(mon, j, j + 1);
                break;
            }
        }
    }
}

bool32 DoesMonHaveAnyMoves(struct Pokemon *mon)
{
    struct BoxPokemon *boxMon = &mon->box;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 existingMove = GetBoxMonData(boxMon, MON_DATA_MOVE1 + i, NULL);
        if (existingMove != MOVE_NONE)
            return TRUE;
    }
    return FALSE;
}

bool32 TryItemUseFusionChange(u8 taskId, TaskFunc task)
{
    u16 targetSpecies = gTasks[taskId].fusionResult;
    s8 *slotPtr = GetCurrentPartySlotPtr();
    *slotPtr = gTasks[taskId].firstFusionSlot;
    if (gTasks[taskId].fusionType == FUSE_MON)
        AnimatePartySlot(gTasks[taskId].secondFusionSlot, 0);
    AnimatePartySlot(*slotPtr, 1);

    if (targetSpecies != SPECIES_NONE)
    {
        gPartyMenuUseExitCallback = TRUE;
        SetWordTaskArg(taskId, tNextFunc, (u32)task);
        gTasks[taskId].func = Task_TryItemUseFusionChange;
        gTasks[taskId].tState = 0;
        gTasks[taskId].tTargetSpecies = targetSpecies;
        gTasks[taskId].tAnimWait = 0;
        return TRUE;
    }
    else
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
        return FALSE;
    }
}

static void RestoreFusionMon(struct Pokemon *mon)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES, NULL) == SPECIES_NONE)
            break;
    }

    if (i >= PARTY_SIZE)
    {
        CopyMonToPC(mon);
    }
    else
    {
        CopyMon(&gPlayerParty[i], mon, sizeof(*mon));
        gPlayerPartyCount = i + 1;
    }
}

static void DeleteInvalidFusionMoves(struct Pokemon *mon, u32 species)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        bool32 toDelete = TRUE;
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
        for (u32 j = 0; learnset[j].move != LEVEL_UP_MOVE_END;j++)
        {
            if (learnset[j].move == move)
            {
                toDelete = FALSE;
                break;
            }
        }
        if (!toDelete)
            continue;
        const u16 *learnset2 = GetSpeciesTeachableLearnset(species);
        for (u32 j = 0; learnset2[j] != MOVE_UNAVAILABLE;j++)
        {
            if (learnset2[j] == move)
            {
                toDelete = FALSE;
                break;
            }
        }
        if (!toDelete)
            continue;
        const u16 *learnset3 = GetSpeciesEggMoves(species);
        for (u32 j = 0; learnset3[j] != MOVE_UNAVAILABLE;j++)
        {
            if (learnset3[j] == move)
            {
                toDelete = FALSE;
                break;
            }
        }
        if (toDelete)
            DeleteMove(mon, move);
    }
}

#if P_FUSION_FORMS
static void SwapFusionMonMoves(struct Pokemon *mon, const u16 moveTable[][2], u32 mode)
{
    u32 oldMoveIndex, newMoveIndex;
    if (mode == FUSE_MON)
    {
        oldMoveIndex = 0;
        newMoveIndex = 1;
    }
    else //mode == UNFUSE_MON
    {
        oldMoveIndex = 1;
        newMoveIndex = 0;
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        for (u32 j = 0; j < 2; j++)
        {
            if (move == moveTable[j][oldMoveIndex])
            {
                u32 pp = GetMovePP(moveTable[j][newMoveIndex]);
                SetMonData(mon, MON_DATA_MOVE1 + i, &moveTable[j][newMoveIndex]);
                SetMonData(mon, MON_DATA_PP1 + i, &pp);
            }
        }
    }

}
#endif //P_FUSION_FORMS

static void Task_TryItemUseFusionChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gTasks[taskId].firstFusionSlot];
    struct Sprite *icon = &gSprites[sPartyMenuBoxes[gTasks[taskId].firstFusionSlot].monSpriteId];
    struct Pokemon *mon2;
    struct Sprite *icon2 = &gSprites[sPartyMenuBoxes[gTasks[taskId].secondFusionSlot].monSpriteId];
    u16 targetSpecies;

    switch (gTasks[taskId].tState)
    {
    case 0:
        if (gTasks[taskId].fusionType == FUSE_MON)
        {
            mon2 = &gPlayerParty[gTasks[taskId].secondFusionSlot];
            CopyMon(&gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex], mon2, sizeof(*mon2));
            ZeroMonData(&gPlayerParty[gTasks[taskId].secondFusionSlot]);
        }
        else
        {
            mon2 = &gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex];
            RestoreFusionMon(mon2);
            ZeroMonData(&gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex]);
        }
        targetSpecies = gTasks[taskId].tTargetSpecies;
        SetMonData(mon, MON_DATA_SPECIES, &targetSpecies);
        CalculateMonStats(mon);
        CompactPartySlots();
        CalculatePlayerPartyCount();
        gTasks[taskId].tState++;
        PlaySE(SE_M_TELEPORT);
        break;
    case 1:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        if (gTasks[taskId].tAnimWait == 0)
        {
            icon->oam.mosaic = TRUE;
            icon->data[0] = 10;
            icon->data[1] = 1;
            icon->data[2] = taskId;
            icon->callback = SpriteCB_FormChangeIconMosaic;
            SetGpuReg(REG_OFFSET_MOSAIC, (icon->data[0] << 12) | (icon->data[1] << 8));
            if (gTasks[taskId].fusionType == FUSE_MON)
            {
                icon2->oam.mosaic = TRUE;
                icon2->data[0] = 10;
                icon2->data[1] = 1;
                icon2->data[2] = taskId;
                icon2->callback = SpriteCB_FormChangeIconMosaic;
                SetGpuReg(REG_OFFSET_MOSAIC, (icon2->data[0] << 12) | (icon2->data[1] << 8));
            }
        }

        if (++gTasks[taskId].tAnimWait == 60)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
            gTasks[taskId].tState++;
        }
        break;
    case 2:
        if (gPaletteFade.active)
            break;
        if (gTasks[taskId].fusionType == FUSE_MON && gTasks[taskId].firstFusionSlot > gTasks[taskId].secondFusionSlot)
        {
            gTasks[taskId].firstFusionSlot--;
            gPartyMenu.slotId--;
        }
        RefreshPartyMenu();
        gTasks[taskId].tState++;
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 16, 0, 0, RGB_WHITEALPHA);
        gTasks[taskId].tState++;
        break;
    case 4:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        PlayCry_Normal(targetSpecies, 0);
        gTasks[taskId].tState++;
        break;
    case 5:
        if (IsCryFinished())
        {
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnTransformed);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].tState++;
        }
        break;
    case 6:
        if (!IsPartyMenuTextPrinterActive())
        {
            if (gTasks[taskId].fusionType == FUSE_MON)
            {
#if P_FUSION_FORMS
#if P_FAMILY_KYUREM
#if P_FAMILY_RESHIRAM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_WHITE)
                    SwapFusionMonMoves(mon, gKyuremWhiteSwapMoveTable, FUSE_MON);
#endif //P_FAMILY_RESHIRAM
#if P_FAMILY_ZEKROM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_BLACK)
                    SwapFusionMonMoves(mon, gKyuremBlackSwapMoveTable, FUSE_MON);
#endif //P_FAMILY_ZEKROM
#endif //P_FAMILY_KYUREM
#endif //P_FUSION_FORMS
                if (gTasks[taskId].moveToLearn != 0)
                    FormChangeTeachMove(taskId, gTasks[taskId].moveToLearn, gTasks[taskId].firstFusionSlot);
            }
            else //(gTasks[taskId].fusionType == UNFUSE_MON)
            {
#if P_FUSION_FORMS
#if P_FAMILY_KYUREM
#if P_FAMILY_RESHIRAM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_WHITE)
                    SwapFusionMonMoves(mon, gKyuremWhiteSwapMoveTable, UNFUSE_MON);
#endif //P_FAMILY_RESHIRAM
#if P_FAMILY_ZEKROM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_BLACK)
                    SwapFusionMonMoves(mon, gKyuremBlackSwapMoveTable, UNFUSE_MON);
#endif //P_FAMILY_ZEKROM
#endif //P_FAMILY_KYUREM
#endif //P_FUSION_FORMS
                if ( gTasks[taskId].tExtraMoveHandling == FORGET_EXTRA_MOVES)
                {
                    DeleteInvalidFusionMoves(mon, gTasks[taskId].fusionResult);
                    if (!DoesMonHaveAnyMoves(mon))
                        FormChangeTeachMove(taskId, MOVE_CONFUSION, gTasks[taskId].firstFusionSlot);
                }
            }
            gTasks[taskId].tState++;
        }
        break;
    case 7:
        gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tNextFunc);
        break;
    }
}

void ItemUseCB_Fusion(u8 taskId, TaskFunc taskFunc)
{
    u16 i;
    struct Task *task = &gTasks[taskId];
    u16 species = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES);
    const struct Fusion *itemFusion = gFusionTablePointers[species];

    PlaySE(SE_SELECT);
    switch (IsFusionMon(species))
    {
        case FALSE: // Cancel if Not a Fuse Mon
            break;
        case UNFUSE_MON:
            if (task->fusionType == FUSE_MON) // Cancel if An already Fused Mon Is Chosen For The Second Fusion Mon
                break;
            if (gPlayerPartyCount == PARTY_SIZE)
            {
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_YourPartysFull, TRUE);
                ScheduleBgCopyTilemapToVram(2);
                task->func = taskFunc;
                return;
            }
            for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // Loops through fusion table and checks if the mon can be unfused
            {
                if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level == 0)
                    continue;
                if (itemFusion[i].itemId == gSpecialVar_ItemId && GetMonData(&gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex], MON_DATA_SPECIES) == itemFusion[i].targetSpecies2)
                {
                    task->fusionType = UNFUSE_MON;
                    task->firstFusion = species;
                    task->firstFusionSlot = gPartyMenu.slotId;
                    task->storageIndex = itemFusion[i].fusionStorageIndex;
                    task->fusionResult = itemFusion[i].targetSpecies1;
                    task->unfuseSecondMon = itemFusion[i].targetSpecies2;
                    task->tExtraMoveHandling = itemFusion[i].extraMoveHandling;
                    task->forgetMove = itemFusion[i].fusionMove;
                    TryItemUseFusionChange(taskId, taskFunc);
                    return;
                }
            }
            break;
        case FUSE_MON:
            if (task->fusionType == FUSE_MON) // Cancel If Second Mon is Another First Fusion Mon
                break;
            for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // Run through the Fusion table for each species and check if the item matches one of the entries
            {
                if (itemFusion[i].itemId == gSpecialVar_ItemId)
                {
                    task->fusionType = FUSE_MON;
                    task->firstFusion = species;
                    task->firstFusionSlot = gPartyMenu.slotId;
                    task->storageIndex = itemFusion[i].fusionStorageIndex;
                    task->func = Task_HandleChooseMonInput;
                    gPartyMenuUseExitCallback = FALSE;
                    sPartyMenuInternal->exitCallback = NULL;
                    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
                    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_SECOND_FUSION);
                    return;
                }
            }
            break;
        case SECOND_FUSE_MON:
            if (task->fusionType != FUSE_MON) // Cancel if Secondary Fusion Mon Chosen First
                break;
            for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // run through fusion table and check if the fusion works
            {
                if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level != 0)
                    continue;
                if (itemFusion[i].itemId == gSpecialVar_ItemId && itemFusion[i].targetSpecies1 == task->firstFusion && itemFusion[i].targetSpecies2 == species)
                {
                    task->storageIndex = itemFusion[i].fusionStorageIndex;
                    task->fusionResult = itemFusion[i].fusingIntoMon;
                    task->secondFusionSlot = gPartyMenu.slotId;
                    task->moveToLearn = itemFusion[i].fusionMove;
                    task->tExtraMoveHandling = itemFusion[i].extraMoveHandling;
                    // Start Fusion
                    TryItemUseFusionChange(taskId, taskFunc);
                    return;
                }
            }
            break;
    }
    // No Effect Exit
    gPartyMenuUseExitCallback = FALSE;
    DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    task->func = taskFunc;
    return;
}

#undef FUSE_MON
#undef UNFUSE_MON
#undef SECOND_FUSE_MON

#undef fusionType
#undef firstFusion
#undef firstFusionSlot
#undef fusionResult
#undef secondFusionSlot
#undef unfuseSecondMon
#undef moveToLearn
#undef forgetMove
#undef storageIndex

static void SpriteCB_FormChangeIconMosaic(struct Sprite *sprite)
{
    u8 taskId = sprite->data[2];

    sprite->data[0] -= sprite->data[1];

    if (sprite->data[0] <= 0)
    {
        if (gTasks[taskId].tAnimWait == 60)
            sprite->data[0] = 0;
        else
            sprite->data[0] = 10;
    }

    SetGpuReg(REG_OFFSET_MOSAIC, (sprite->data[0] << 12) | (sprite->data[1] << 8));

    if (sprite->data[0] == 0)
    {
        sprite->oam.mosaic = FALSE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void Task_TryItemUseFormChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 targetSpecies;
    struct Sprite *icon = &gSprites[sPartyMenuBoxes[gPartyMenu.slotId].monSpriteId];

    switch (gTasks[taskId].tState)
    {
    case 0:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        SetMonData(mon, MON_DATA_SPECIES, &targetSpecies);
        TrySetDayLimitToFormChange(mon);
        CalculateMonStats(mon);
        gTasks[taskId].tState++;
        break;
    case 1:
        gTasks[taskId].tState++;
        break;
    case 2:
        PlaySE(SE_M_TELEPORT);
        gTasks[taskId].tState++;
        break;
    case 3:
        targetSpecies = gTasks[taskId].tTargetSpecies;

        if (gTasks[taskId].tAnimWait == 0)
        {
            FreeAndDestroyMonIconSprite(icon);
            CreatePartyMonIconSpriteParameterized(targetSpecies, GetMonData(mon, MON_DATA_PERSONALITY, NULL), &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            icon->oam.mosaic = TRUE;
            icon->data[0] = 10;
            icon->data[1] = 1;
            icon->data[2] = taskId;
            icon->callback = SpriteCB_FormChangeIconMosaic;
            SetGpuReg(REG_OFFSET_MOSAIC, (icon->data[0] << 12) | (icon->data[1] << 8));
        }

        if (++gTasks[taskId].tAnimWait == 60)
            gTasks[taskId].tState++;

        break;
    case 4:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        PlayCry_Normal(targetSpecies, 0);
        gTasks[taskId].tState++;
        break;
    case 5:
        if (IsCryFinished())
        {
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnTransformed);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].tState++;
        }

        break;
    case 6:
        if (!IsPartyMenuTextPrinterActive())
        {
            if (gTasks[taskId].tRotomCatalog)
            {
                u32 i;
                for (i = 0; i < ARRAY_COUNT(sRotomFormChangeMoves); i++)
                    DeleteMove(mon, sRotomFormChangeMoves[i]);

                if (I_ROTOM_CATALOG_THUNDER_SHOCK < GEN_9 && gSpecialVar_0x8000 == ROTOM_BASE_MOVE)
                {
                    if (!DoesMonHaveAnyMoves(mon))
                        FormChangeTeachMove(taskId, gSpecialVar_0x8000, gPartyMenu.slotId);
                }
                else
                    FormChangeTeachMove(taskId, gSpecialVar_0x8000, gPartyMenu.slotId);
            }

            gTasks[taskId].tState++;
        }
        break;
    case 7:
        gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tNextFunc);
        break;
    }
}

static void StartPartyMonFormChangeAnimation(u8 taskId, u16 targetSpecies, TaskFunc nextTask)
{
    gTasks[taskId].tState = 1;
    gTasks[taskId].tTargetSpecies = targetSpecies;
    gTasks[taskId].tAnimWait = 0;
    gTasks[taskId].tRotomCatalog = FALSE;
    SetWordTaskArg(taskId, tNextFunc, (u32)nextTask);
    gTasks[taskId].func = Task_TryItemUseFormChange;
}

bool32 TryItemUseFormChange(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u32 targetSpecies = GetFormChangeTargetSpecies(mon, FORM_CHANGE_ITEM_USE, gSpecialVar_ItemId);

    if (targetSpecies != currentSpecies)
    {
        gPartyMenuUseExitCallback = TRUE;
        SetWordTaskArg(taskId, tNextFunc, (u32)task);
        gTasks[taskId].func = Task_TryItemUseFormChange;
        gTasks[taskId].tState = 0;
        gTasks[taskId].tTargetSpecies = targetSpecies;
        gTasks[taskId].tAnimWait = 0;
        gTasks[taskId].tRotomCatalog = (gSpecialVar_ItemId == ITEM_ROTOM_CATALOG);
        return TRUE;
    }
    else
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
        return FALSE;
    }
}

void ItemUseCB_FormChange(u8 taskId, TaskFunc task)
{
    TryItemUseFormChange(taskId, task);
}

void ItemUseCB_FormChange_ConsumedOnUse(u8 taskId, TaskFunc task)
{
    if (TryItemUseFormChange(taskId, task))
        RemoveBagItem(gSpecialVar_ItemId, 1);
}

void ItemUseCB_RotomCatalog(u8 taskId, TaskFunc task)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ROTOM_CATALOG);
    DisplaySelectionWindow(SELECTWINDOW_CATALOG);
    DisplayPartyMenuStdMessage(PARTY_MSG_WHICH_APPLIANCE);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

bool32 TryMultichoiceFormChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u32 targetSpecies = GetFormChangeTargetSpecies(mon, FORM_CHANGE_ITEM_USE_MULTICHOICE, gSpecialVar_ItemId);

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);

    if (targetSpecies != currentSpecies)
    {
        if (gSpecialVar_ItemId == ITEM_ROTOM_CATALOG || gSpecialVar_ItemId == ITEM_BURMY_BINDER)
            RemoveBagItem(gSpecialVar_ItemId, 1);

        gPartyMenuUseExitCallback = TRUE;
        SetWordTaskArg(taskId, tNextFunc, (u32)Task_ClosePartyMenuAfterText);
        gTasks[taskId].func = Task_TryItemUseFormChange;
        gTasks[taskId].tState = 0;
        gTasks[taskId].tTargetSpecies = targetSpecies;
        gTasks[taskId].tAnimWait = 0;
        gTasks[taskId].tRotomCatalog = (gSpecialVar_ItemId == ITEM_ROTOM_CATALOG);
        return TRUE;
    }
    else
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        return FALSE;
    }
}

static void CursorCb_CatalogBulb(u8 taskId)
{
    gSpecialVar_Result = 0;
    gSpecialVar_0x8000 = ROTOM_BASE_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogOven(u8 taskId)
{
    gSpecialVar_Result = 1;
    gSpecialVar_0x8000 = ROTOM_HEAT_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogWashing(u8 taskId)
{
    gSpecialVar_Result = 2;
    gSpecialVar_0x8000 = ROTOM_WASH_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogFridge(u8 taskId)
{
    gSpecialVar_Result = 3;
    gSpecialVar_0x8000 = ROTOM_FROST_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogFan(u8 taskId)
{
    gSpecialVar_Result = 4;
    gSpecialVar_0x8000 = ROTOM_FAN_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogMower(u8 taskId)
{
    gSpecialVar_Result = 5;
    gSpecialVar_0x8000 = ROTOM_MOW_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogPlant(u8 taskId)
{
    gSpecialVar_Result = 0;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogSandy(u8 taskId)
{
    gSpecialVar_Result = 1;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogTrash(u8 taskId)
{
    gSpecialVar_Result = 2;
    TryMultichoiceFormChange(taskId);
}

void ItemUseCB_ZygardeCube(u8 taskId, TaskFunc task)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ZYGARDE_CUBE);
    DisplaySelectionWindow(SELECTWINDOW_ZYGARDECUBE);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

void ItemUseCB_BurmyBinder(u8 taskId, TaskFunc task)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_BURMY_BINDER);
    DisplaySelectionWindow(SELECTWINDOW_BURMY_BINDER);
    sPartyMenuInternal->windowId[1] = AddWindow(&sWhichCloakMsgWindowTemplate);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[1], FALSE, 0x4F, 13);
    StringExpandPlaceholders(gStringVar4, sText_WhichCloak);
    AddTextPrinterParameterized(sPartyMenuInternal->windowId[1], FONT_NORMAL, gStringVar4, 0, 1, 0, 0);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_ChangeForm(u8 taskId)
{
    gSpecialVar_Result = 0;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_ChangeAbility(u8 taskId)
{
    gSpecialVar_Result = 1;
    TryMultichoiceFormChange(taskId);
}

void TryItemHoldFormChange(struct Pokemon *mon, s8 slotId)
{
    u32 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u32 targetSpecies = GetFormChangeTargetSpecies(mon, FORM_CHANGE_ITEM_HOLD, 0);
    if (targetSpecies != currentSpecies)
    {
        PlayCry_NormalNoDucking(targetSpecies, 0, CRY_VOLUME_RS, CRY_VOLUME_RS);
        SetMonData(mon, MON_DATA_SPECIES, &targetSpecies);
        FreeAndDestroyMonIconSprite(&gSprites[sPartyMenuBoxes[slotId].monSpriteId]);
        CreatePartyMonIconSpriteParameterized(targetSpecies, GetMonData(mon, MON_DATA_PERSONALITY, NULL), &sPartyMenuBoxes[slotId], 1);
        CalculateMonStats(mon);
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[slotId]);
    }
}

#undef tState
#undef tTargetSpecies
#undef tAnimWait
#undef tNextFunc
#undef tRotomCatalog

u8 GetItemEffectType(u16 item)
{
    u32 statusCure;
    const u8 *itemEffect = GetItemEffect(item);

    if (itemEffect == NULL)
        return ITEM_EFFECT_NONE;

    if ((itemEffect[0] & ITEM0_DIRE_HIT) || itemEffect[1] || (itemEffect[3] & ITEM3_GUARD_SPEC))
        return ITEM_EFFECT_X_ITEM;
    else if (itemEffect[0] & ITEM0_SACRED_ASH)
        return ITEM_EFFECT_SACRED_ASH;
    else if (itemEffect[3] & ITEM3_LEVEL_UP)
        return ITEM_EFFECT_RAISE_LEVEL;

    statusCure = itemEffect[3] & ITEM3_STATUS_ALL;
    if (statusCure || (itemEffect[0] >> 7))
    {
        if (statusCure == ITEM3_SLEEP)
            return ITEM_EFFECT_CURE_SLEEP;
        else if (statusCure == ITEM3_POISON)
            return ITEM_EFFECT_CURE_POISON;
        else if (statusCure == ITEM3_BURN)
            return ITEM_EFFECT_CURE_BURN;
        else if (statusCure == ITEM3_FREEZE)
            return ITEM_EFFECT_CURE_FREEZE_FROSTBITE;
        else if (statusCure == ITEM3_PARALYSIS)
            return ITEM_EFFECT_CURE_PARALYSIS;
        else if (statusCure == ITEM3_CONFUSION)
            return ITEM_EFFECT_CURE_CONFUSION;
        else if (itemEffect[0] >> 7 && !statusCure)
            return ITEM_EFFECT_CURE_INFATUATION;
        else
            return ITEM_EFFECT_CURE_ALL_STATUS;
    }

    if (itemEffect[4] & (ITEM4_REVIVE | ITEM4_HEAL_HP))
        return ITEM_EFFECT_HEAL_HP;
    else if (itemEffect[4] & ITEM4_EV_ATK)
        return ITEM_EFFECT_ATK_EV;
    else if (itemEffect[4] & ITEM4_EV_HP)
        return ITEM_EFFECT_HP_EV;
    else if (itemEffect[5] & ITEM5_EV_SPATK)
        return ITEM_EFFECT_SPATK_EV;
    else if (itemEffect[5] & ITEM5_EV_SPDEF)
        return ITEM_EFFECT_SPDEF_EV;
    else if (itemEffect[5] & ITEM5_EV_SPEED)
        return ITEM_EFFECT_SPEED_EV;
    else if (itemEffect[5] & ITEM5_EV_DEF)
        return ITEM_EFFECT_DEF_EV;
    else if (itemEffect[4] & ITEM4_EVO_STONE)
        return ITEM_EFFECT_EVO_STONE;
    else if (itemEffect[4] & ITEM4_PP_UP)
        return ITEM_EFFECT_PP_UP;
    else if (itemEffect[5] & ITEM5_PP_MAX)
        return ITEM_EFFECT_PP_MAX;
    else if (itemEffect[4] & (ITEM4_HEAL_PP | ITEM4_HEAL_PP_ONE))
        return ITEM_EFFECT_HEAL_PP;
    else
        return ITEM_EFFECT_NONE;
}

static void TryTutorSelectedMon(u8 taskId)
{
    struct Pokemon *mon;
    s16 *move;

    if (!gPaletteFade.active)
    {
        if (!TM_WithdrawPcMon())
        {
            DisplayLearnMoveMessageAndClose(taskId, gText_PkmnCantLearnMove);
            return;
        }
        mon = &gPlayerParty[gPartyMenu.slotId];
        move = &gPartyMenu.data1;
        GetMonNickname(mon, gStringVar1);
        gPartyMenu.data1 = gSpecialVar_0x8005;
        StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
        move[1] = 2;
        switch (CanTeachMove(mon, gPartyMenu.data1))
        {
        case CANNOT_LEARN_MOVE:
            DisplayLearnMoveMessageAndClose(taskId, gText_PkmnCantLearnMove);
            return;
        case ALREADY_KNOWS_MOVE:
            DisplayLearnMoveMessageAndClose(taskId, gText_PkmnAlreadyKnows);
            return;
        default:
            if (GiveMoveToMon(mon, gPartyMenu.data1) != MON_HAS_MAX_MOVES)
            {
                Task_LearnedMove(taskId);
                return;
            }
            break;
        }
        DisplayLearnMoveMessage(gText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
    }
}

void CB2_PartyMenuFromStartMenu(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD,
                  (IsInEliteFourArea() ? PARTY_LAYOUT_SINGLE : PARTY_LAYOUT_SINGLE_PC),
                  PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldWithOpenMenu);
}

// Giving an item by selecting Give from the bag menu
// As opposted to by selecting Give in the party menu, which is handled by CursorCb_Give
void CB2_ChooseMonToGiveItem(void)
{
    MainCallback callback = (CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE) ? CB2_ReturnToBagMenu : CB2_ReturnToPyramidBagMenu;
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_GIVE_ITEM, FALSE, PARTY_MSG_GIVE_TO_WHICH_MON, Task_HandleChooseMonInput, callback);
    gPartyMenu.bagItem = gSpecialVar_ItemId;
}

static void TryGiveItemOrMailToSelectedMon(u8 taskId)
{
    sPartyMenuItemId = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
    if (sPartyMenuItemId == ITEM_NONE)
    {
        GiveItemOrMailToSelectedMon(taskId);
    }
    else if (ItemIsMail(sPartyMenuItemId))
    {
        DisplayItemMustBeRemovedFirstMessage(taskId);
    }
    else
    {
        DisplayAlreadyHoldingItemSwitchMessage(&gPlayerParty[gPartyMenu.slotId], sPartyMenuItemId, TRUE);
        gTasks[taskId].func = Task_SwitchItemsFromBagYesNo;
    }
}

static void GiveItemOrMailToSelectedMon(u8 taskId)
{
    if (ItemIsMail(gPartyMenu.bagItem))
    {
        RemoveBagItem(gPartyMenu.bagItem, 1);
        sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMonFromBag;
        Task_ClosePartyMenu(taskId);
    }
    else
    {
        GiveItemToSelectedMon(taskId);
    }
}

static void GiveItemToSelectedMon(u8 taskId)
{
    u16 item;

    if (!gPaletteFade.active)
    {
        item = gPartyMenu.bagItem;
        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], item, FALSE, 1);
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
        RemoveBagItem(item, 1);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
    }
}

static void Task_UpdateHeldItemSpriteAndClosePartyMenu(u8 taskId)
{
    s8 slot = gPartyMenu.slotId;

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        UpdatePartyMonHeldItemSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
        Task_ClosePartyMenu(taskId);
    }
}

static void CB2_WriteMailToGiveMonFromBag(void)
{
    u8 mail;

    GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.bagItem);
    mail = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL);
    DoEasyChatScreen(
        EASY_CHAT_TYPE_MAIL,
        gSaveBlock1Ptr->mail[mail].words,
        CB2_ReturnToPartyOrBagMenuFromWritingMail,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    // Canceled writing mail
    if (gSpecialVar_Result == FALSE)
    {
        TakeMailFromMon(mon);
        SetMonData(mon, MON_DATA_HELD_ITEM, &sPartyMenuItemId);
        RemoveBagItem(sPartyMenuItemId, 1);
        ReturnGiveItemToBagOrPC(item);
        SetMainCallback2(gPartyMenu.exitCallback);
    }
    // Wrote mail
    else
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_DisplayGaveMailFromBagMessage, gPartyMenu.exitCallback);
    }
}

static void Task_DisplayGaveMailFromBagMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sPartyMenuItemId != ITEM_NONE)
            DisplaySwitchedHeldItemMessage(gPartyMenu.bagItem, sPartyMenuItemId, FALSE);
        else
            DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.bagItem, FALSE, 1);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
    }
}

static void Task_SwitchItemsFromBagYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSwitchItemsFromBagYesNoInput;
    }
}

static void Task_HandleSwitchItemsFromBagYesNoInput(u8 taskId)
{
    u16 item;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes, switch items
        item = gPartyMenu.bagItem;
        RemoveBagItem(item, 1);
        if (AddBagItem(sPartyMenuItemId, 1) == FALSE)
        {
            ReturnGiveItemToBagOrPC(item);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        else if (ItemIsMail(item))
        {
            sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMonFromBag;
            Task_ClosePartyMenu(taskId);
        }
        else
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
            DisplaySwitchedHeldItemMessage(item, sPartyMenuItemId, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1: // No, dont switch items
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        break;
    }
}

static void DisplayItemMustBeRemovedFirstMessage(u8 taskId)
{
    DisplayPartyMenuMessage(gText_RemoveMailBeforeItem, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
}

// Returns FALSE if there was no space to return the item
// but there always should be, and the return is ignored in all uses
static bool8 ReturnGiveItemToBagOrPC(u16 item)
{
    if (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM)
        return AddBagItem(item, 1);
    else
        return AddPCItem(item, 1);
}

void ChooseMonToGiveMailFromMailbox(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_GIVE_MAILBOX_MAIL, FALSE, PARTY_MSG_GIVE_TO_WHICH_MON, Task_HandleChooseMonInput, Mailbox_ReturnToMailListAfterDeposit);
}

static void TryGiveMailToSelectedMon(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    struct Mail *mail;

    gPartyMenuUseExitCallback = FALSE;
    mail = &gSaveBlock1Ptr->mail[gPlayerPCItemPageInfo.itemsAbove + PARTY_SIZE + gPlayerPCItemPageInfo.cursorPos];
    if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
    {
        DisplayPartyMenuMessage(gText_PkmnHoldingItemCantHoldMail, TRUE);
    }
    else
    {
        GiveMailToMon(mon, mail);
        ClearMail(mail);
        DisplayPartyMenuMessage(gText_MailTransferredFromMailbox, TRUE);
    }
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
}

void InitChooseHalfPartyForBattle(u8 unused)
{
    ClearSelectedPartyOrder();
    InitPartyMenu(PARTY_MENU_TYPE_CHOOSE_HALF, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, gMain.savedCallback);
    gPartyMenu.task = Task_ValidateChosenHalfParty;
}

void ClearSelectedPartyOrder(void)
{
    memset(gSelectedOrderFromParty, 0, sizeof(gSelectedOrderFromParty));
}

static u8 GetPartySlotEntryStatus(s8 slot)
{
    if (GetBattleEntryEligibility(&gPlayerParty[slot]) == FALSE)
        return 2;
    if (HasPartySlotAlreadyBeenSelected(slot + 1) == TRUE)
        return 1;
    return 0;
}

static bool8 GetBattleEntryEligibility(struct Pokemon *mon)
{
    u32 species;

    if (GetMonData(mon, MON_DATA_IS_EGG)
        || GetMonData(mon, MON_DATA_LEVEL) > GetBattleEntryLevelCap()
        || (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY)
            && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY)
            && GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE))
    {
        return FALSE;
    }

    switch (VarGet(VAR_FRONTIER_FACILITY))
    {
    case FACILITY_MULTI_OR_EREADER:
        if (GetMonData(mon, MON_DATA_HP) != 0)
            return TRUE;
        return FALSE;
    case FACILITY_UNION_ROOM:
        return TRUE;
    default: // Battle Frontier
        species = GetMonData(mon, MON_DATA_SPECIES);
        if (gSpeciesInfo[species].isFrontierBanned)
            return FALSE;
        return TRUE;
    }
}

static u8 CheckBattleEntriesAndGetMessage(void)
{
    u8 maxBattlers;
    u8 i, j;
    u8 facility;
    struct Pokemon *party = gPlayerParty;
    u8 minBattlers = GetMinBattleEntries();
    u8 *order = gSelectedOrderFromParty;

    if (order[minBattlers - 1] == 0)
    {
        if (minBattlers == 1)
            return PARTY_MSG_NO_MON_FOR_BATTLE;
        ConvertIntToDecimalStringN(gStringVar1, minBattlers, STR_CONV_MODE_LEFT_ALIGN, 1);
        return PARTY_MSG_X_MONS_ARE_NEEDED;
    }

    facility = VarGet(VAR_FRONTIER_FACILITY);
    if (facility == FACILITY_UNION_ROOM || facility == FACILITY_MULTI_OR_EREADER)
        return 0xFF;

    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers - 1; i++)
    {
        u16 species = GetMonData(&party[order[i] - 1], MON_DATA_SPECIES);
        u16 item = GetMonData(&party[order[i] - 1], MON_DATA_HELD_ITEM);
        for (j = i + 1; j < maxBattlers; j++)
        {
            if (species == GetMonData(&party[order[j] - 1], MON_DATA_SPECIES))
                return PARTY_MSG_MONS_CANT_BE_SAME;
            if (item != ITEM_NONE && item == GetMonData(&party[order[j] - 1], MON_DATA_HELD_ITEM))
                return PARTY_MSG_NO_SAME_HOLD_ITEMS;
        }
    }

    return 0xFF;
}

static bool8 HasPartySlotAlreadyBeenSelected(u8 slot)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
    {
        if (gSelectedOrderFromParty[i] == slot)
            return TRUE;
    }
    return FALSE;
}

static void Task_ValidateChosenHalfParty(u8 taskId)
{
    u8 msgId = CheckBattleEntriesAndGetMessage();

    if (msgId != 0xFF)
    {
        PlaySE(SE_FAILURE);
        DisplayPartyMenuStdMessage(msgId);
        gTasks[taskId].func = Task_ContinueChoosingHalfParty;
    }
    else
    {
        PlaySE(SE_SELECT);
        Task_ClosePartyMenu(taskId);
    }
}

static void Task_ContinueChoosingHalfParty(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
    {
        PlaySE(SE_SELECT);
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static u8 GetMaxBattleEntries(void)
{
    switch (VarGet(VAR_FRONTIER_FACILITY))
    {
    case FACILITY_MULTI_OR_EREADER:
        return MULTI_PARTY_SIZE;
    case FACILITY_UNION_ROOM:
        return UNION_ROOM_PARTY_SIZE;
    default: // Battle Frontier
        return gSpecialVar_0x8005;
    }
}

static u8 GetMinBattleEntries(void)
{
    switch (VarGet(VAR_FRONTIER_FACILITY))
    {
    case FACILITY_MULTI_OR_EREADER:
        return 1;
    case FACILITY_UNION_ROOM:
        return UNION_ROOM_PARTY_SIZE;
    default: // Battle Frontier
        return gSpecialVar_0x8005;
    }
}

static u8 GetBattleEntryLevelCap(void)
{
    switch (VarGet(VAR_FRONTIER_FACILITY))
    {
    case FACILITY_MULTI_OR_EREADER:
        return MAX_LEVEL;
    case FACILITY_UNION_ROOM:
        return UNION_ROOM_MAX_LEVEL;
    default: // Battle Frontier
        if (gSpecialVar_0x8004 == FRONTIER_LVL_50)
            return FRONTIER_MAX_LEVEL_50;
        return FRONTIER_MAX_LEVEL_OPEN;
    }
}

static const u8 *GetFacilityCancelString(void)
{
    u8 facilityNum = VarGet(VAR_FRONTIER_FACILITY);

    if (!(facilityNum != FACILITY_UNION_ROOM && facilityNum != FACILITY_MULTI_OR_EREADER))
        return gText_CancelBattle;
    else if (facilityNum == FRONTIER_FACILITY_DOME && gSpecialVar_0x8005 == 2)
        return gText_ReturnToWaitingRoom;
    else
        return gText_CancelChallenge;
}

void ChooseMonForTradingBoard(u8 menuType, MainCallback callback)
{
    InitPartyMenu(menuType, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, callback);
}

void ChooseMonForMoveTutor(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, IsInEliteFourArea() ? PARTY_LAYOUT_SINGLE : PARTY_LAYOUT_SINGLE_PC, PARTY_ACTION_MOVE_TUTOR, FALSE, PARTY_MSG_TEACH_WHICH_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ChooseMonForWirelessMinigame(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_MINIGAME, PARTY_LAYOUT_SINGLE, PARTY_ACTION_MINIGAME, FALSE, PARTY_MSG_CHOOSE_MON_OR_CANCEL, Task_HandleChooseMonInput, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static u8 GetPartyLayoutFromBattleType(void)
{
    if (IsMultiBattle() == TRUE)
        return PARTY_LAYOUT_MULTI;
    if (!IsDoubleBattle() || gPlayerPartyCount == 1) // Draw the single layout in a double battle where the player has only one pokemon.
        return PARTY_LAYOUT_SINGLE;
    return PARTY_LAYOUT_DOUBLE;
}

void OpenPartyMenuInBattle(u8 partyAction)
{
    if (partyAction == PARTY_ACTION_SEND_MON_TO_BOX)
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), partyAction, FALSE, PARTY_MSG_CHOOSE_MON_FOR_BOX, Task_HandleChooseMonInput, ReshowBlankBattleScreenAfterMenu);
    else
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), partyAction, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_SetUpReshowBattleScreenAfterMenu);

    ReshowBattleScreenDummy();
    UpdatePartyToBattleOrder();
}

void ChooseMonForInBattleItem(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), PARTY_ACTION_USE_ITEM, FALSE, PARTY_MSG_USE_ON_WHICH_MON, Task_HandleChooseMonInput, CB2_ReturnToBagMenu);
    ReshowBattleScreenDummy();
    UpdatePartyToBattleOrder();
}

// TRUE if the mon in this party slot is currently on the field (its battler is active).
static bool8 IsPartySlotInBattle(u8 slot)
{
    u32 i;

    for (i = 0; i < gBattlersCount; i++)
    {
        if (IsOnPlayerSide(i) && GetPartyIdFromBattleSlot(slot) == gBattlerPartyIndexes[i])
            return TRUE;
    }
    return FALSE;
}

static u8 GetPartyMenuActionsTypeInBattle(struct Pokemon *mon)
{
    if (GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_IS_EGG) == FALSE)
    {
        if (gPartyMenu.action == PARTY_ACTION_SEND_OUT)
            return ACTIONS_SEND_OUT;
        if (!(gBattleTypeFlags & BATTLE_TYPE_ARENA) && !IsPartySlotInBattle(gPartyMenu.slotId))
            return ACTIONS_SHIFT;
    }
    return ACTIONS_SUMMARY_ONLY;
}

static bool8 TrySwitchInPokemon(void)
{
    u8 slot = GetCursorSelectionMonId();
    u8 newSlot;
    u8 i;

    // In a multi battle, slots 1, 4, and 5 are the partner's Pokémon
    if (IsMultiBattle() == TRUE && (slot == 1 || slot == 4 || slot == 5))
    {
        StringCopy(gStringVar1, GetTrainerPartnerName());
        StringExpandPlaceholders(gStringVar4, gText_CantSwitchWithAlly);
        return FALSE;
    }
    if (GetMonData(&gPlayerParty[slot], MON_DATA_HP) == 0)
    {
        GetMonNickname(&gPlayerParty[slot], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnHasNoEnergy);
        return FALSE;
    }
    for (i = 0; i < gBattlersCount; i++)
    {
        if (IsOnPlayerSide(i) && GetPartyIdFromBattleSlot(slot) == gBattlerPartyIndexes[i])
        {
            GetMonNickname(&gPlayerParty[slot], gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyInBattle);
            return FALSE;
        }
    }
    if (GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
    {
        StringExpandPlaceholders(gStringVar4, gText_EggCantBattle);
        return FALSE;
    }
    if (GetPartyIdFromBattleSlot(slot) == gBattleStruct->prevSelectedPartySlot)
    {
        GetMonNickname(&gPlayerParty[slot], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadySelected);
        return FALSE;
    }
    if (gPartyMenu.action == PARTY_ACTION_ABILITY_PREVENTS)
    {
        SetMonPreventsSwitchingString();
        return FALSE;
    }
    if (gPartyMenu.action == PARTY_ACTION_CANT_SWITCH)
    {
        u8 currBattler = gBattlerInMenuId;
        GetMonNickname(&gPlayerParty[GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[currBattler])], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnCantSwitchOut);
        return FALSE;
    }
    gSelectedMonPartyId = GetPartyIdFromBattleSlot(slot);
    gPartyMenuUseExitCallback = TRUE;
    newSlot = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[gBattlerInMenuId]);
    SwitchPartyMonSlots(newSlot, slot);
    SwapPartyPokemon(&gPlayerParty[newSlot], &gPlayerParty[slot]);
    return TRUE;
}

void BufferBattlePartyCurrentOrder(void)
{
    BufferBattlePartyOrder(gBattlePartyCurrentOrder, GetPlayerFlankId());
}

static void BufferBattlePartyOrder(u8 *partyBattleOrder, u8 flankId)
{
    u8 partyIds[PARTY_SIZE];
    int i, j;

    if (IsMultiBattle() == TRUE)
    {
        // Party ids are packed in 4 bits at a time
        // i.e. the party id order below would be 0, 3, 5, 4, 2, 1, and the two parties would be 0,5,4 and 3,2,1
        if (flankId != 0)
        {
            partyBattleOrder[0] = 0 | (3 << 4);
            partyBattleOrder[1] = 5 | (4 << 4);
            partyBattleOrder[2] = 2 | (1 << 4);
        }
        else
        {
            partyBattleOrder[0] = 3 | (0 << 4);
            partyBattleOrder[1] = 2 | (1 << 4);
            partyBattleOrder[2] = 5 | (4 << 4);
        }
        return;
    }
    else if (IsDoubleBattle() == FALSE)
    {
        j = 1;
        partyIds[0] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIds[0])
            {
                partyIds[j] = i;
                j++;
            }
        }
    }
    else
    {
        j = 2;
        partyIds[0] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
        partyIds[1] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT)];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIds[0] && i != partyIds[1])
            {
                partyIds[j] = i;
                j++;
            }
        }
    }
    for (i = 0; i < (int)ARRAY_COUNT(gBattlePartyCurrentOrder); i++)
        partyBattleOrder[i] = (partyIds[0 + (i * 2)] << 4) | partyIds[1 + (i * 2)];
}

void BufferBattlePartyCurrentOrderBySide(u8 battler, u8 flankId)
{
    BufferBattlePartyOrderBySide(gBattleStruct->battlerPartyOrders[battler], flankId, battler);
}

// when IsOnPlayerSide(battlerId), this function is identical the one above
static void BufferBattlePartyOrderBySide(u8 *partyBattleOrder, u8 flankId, u8 battler)
{
    u8 partyIndexes[PARTY_SIZE];
    int i, j;

    u8 leftBattler;
    if (IsOnPlayerSide(battler))
        leftBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    else
        leftBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);

    if (IsMultiBattle() == TRUE)
    {
        if (flankId != 0)
        {
            partyBattleOrder[0] = 0 | (3 << 4);
            partyBattleOrder[1] = 5 | (4 << 4);
            partyBattleOrder[2] = 2 | (1 << 4);
        }
        else
        {
            partyBattleOrder[0] = 3 | (0 << 4);
            partyBattleOrder[1] = 2 | (1 << 4);
            partyBattleOrder[2] = 5 | (4 << 4);
        }
        return;
    }
    else if (IsDoubleBattle() == FALSE)
    {
        j = 1;
        partyIndexes[0] = gBattlerPartyIndexes[leftBattler];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIndexes[0])
            {
                partyIndexes[j] = i;
                j++;
            }
        }
    }
    else
    {
        u8 rightBattler;
        if (IsOnPlayerSide(battler))
            rightBattler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
        else
            rightBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);

        j = 2;
        partyIndexes[0] = gBattlerPartyIndexes[leftBattler];
        partyIndexes[1] = gBattlerPartyIndexes[rightBattler];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIndexes[0] && i != partyIndexes[1])
            {
                partyIndexes[j] = i;
                j++;
            }
        }
    }

    for (i = 0; i < 3; i++)
        partyBattleOrder[i] = (partyIndexes[0 + (i * 2)] << 4) | partyIndexes[1 + (i * 2)];
}

void SwitchPartyOrderLinkMulti(u8 battler, u8 slot, u8 slot2)
{
    u8 partyIds[PARTY_SIZE];
    u8 tempSlot = 0;
    int i, j;
    u8 *partyBattleOrder;
    u8 partyIdBuffer;

    if (IsMultiBattle())
    {
        partyBattleOrder = gBattleStruct->battlerPartyOrders[battler];
        for (i = j = 0; i < PARTY_SIZE / 2; j++, i++)
        {
            partyIds[j] = partyBattleOrder[i] >> 4;
            j++;
            partyIds[j] = partyBattleOrder[i] & 0xF;
        }
        partyIdBuffer = partyIds[slot2];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (partyIds[i] == slot)
            {
                tempSlot = partyIds[i];
                partyIds[i] = partyIdBuffer;
                break;
            }
        }
        if (i != PARTY_SIZE)
        {
            partyIds[slot2] = tempSlot;
            partyBattleOrder[0] = (partyIds[0] << 4) | partyIds[1];
            partyBattleOrder[1] = (partyIds[2] << 4) | partyIds[3];
            partyBattleOrder[2] = (partyIds[4] << 4) | partyIds[5];
        }
    }
}

static u8 GetPartyIdFromBattleSlot(u8 slot)
{
    u8 modResult = slot & 1;
    u8 retVal;

    slot /= 2;
    if (modResult != 0)
        retVal = gBattlePartyCurrentOrder[slot] & 0xF;
    else
        retVal = gBattlePartyCurrentOrder[slot] >> 4;
    return retVal;
}

static void SetPartyIdAtBattleSlot(u8 slot, u8 setVal)
{
    bool32 modResult = slot & 1;

    slot /= 2;
    if (modResult != 0)
        gBattlePartyCurrentOrder[slot] = (gBattlePartyCurrentOrder[slot] & 0xF0) | setVal;
    else
        gBattlePartyCurrentOrder[slot] = (gBattlePartyCurrentOrder[slot] & 0xF) | (setVal << 4);
}

void SwitchPartyMonSlots(u8 slot, u8 slot2)
{
    u8 partyId = GetPartyIdFromBattleSlot(slot);
    SetPartyIdAtBattleSlot(slot, GetPartyIdFromBattleSlot(slot2));
    SetPartyIdAtBattleSlot(slot2, partyId);
}

u8 GetPartyIdFromBattlePartyId(u8 battlePartyId)
{
    u8 i, j;

    for (j = i = 0; i < (int)ARRAY_COUNT(gBattlePartyCurrentOrder); j++, i++)
    {
        if ((gBattlePartyCurrentOrder[i] >> 4) != battlePartyId)
        {
            j++;
            if ((gBattlePartyCurrentOrder[i] & 0xF) == battlePartyId)
                return j;
        }
        else
        {
            return j;
        }
    }
    return 0;
}

static void UpdatePartyToBattleOrder(void)
{
    struct Pokemon *partyBuffer = Alloc(sizeof(gPlayerParty));
    u8 i;

    memcpy(partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < PARTY_SIZE; i++)
        memcpy(&gPlayerParty[GetPartyIdFromBattlePartyId(i)], &partyBuffer[i], sizeof(struct Pokemon));
    Free(partyBuffer);
}

static void UpdatePartyToFieldOrder(void)
{
    struct Pokemon *partyBuffer = Alloc(sizeof(gPlayerParty));
    u8 i;

    memcpy(partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < PARTY_SIZE; i++)
        memcpy(&gPlayerParty[GetPartyIdFromBattleSlot(i)], &partyBuffer[i], sizeof(struct Pokemon));
    Free(partyBuffer);
}

static void UNUSED SwitchAliveMonIntoLeadSlot(void)
{
    u8 i;
    struct Pokemon *mon;
    u8 partyId;

    for (i = 1; i < PARTY_SIZE; i++)
    {
        mon = &gPlayerParty[GetPartyIdFromBattleSlot(i)];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) != 0)
        {
            partyId = GetPartyIdFromBattleSlot(0);
            SwitchPartyMonSlots(0, i);
            SwapPartyPokemon(&gPlayerParty[partyId], mon);
            break;
        }
    }
}

static void CB2_SetUpExitToBattleScreen(void)
{
    SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
}

void ShowPartyMenuToShowcaseMultiBattleParty(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_MULTI_SHOWCASE, PARTY_LAYOUT_MULTI_SHOWCASE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_NONE, Task_InitMultiPartnerPartySlideIn, gMain.savedCallback);
}

#define tXPos  data[0]

static void Task_InitMultiPartnerPartySlideIn(u8 taskId)
{
    // The first slide step also sets the sprites offscreen
    gTasks[taskId].tXPos = 256;
    SlideMultiPartyMenuBoxSpritesOneStep(taskId);
    ChangeBgX(2, 0x10000, BG_COORD_SET);
    gTasks[taskId].func = Task_MultiPartnerPartySlideIn;
}

static void Task_MultiPartnerPartySlideIn(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 i;

    if (!gPaletteFade.active)
    {
        tXPos -= 8;
        SlideMultiPartyMenuBoxSpritesOneStep(taskId);
        if (tXPos == 0)
        {
            for (i = MULTI_PARTY_SIZE; i < PARTY_SIZE; i++)
            {
                if (gMultiPartnerParty[i - MULTI_PARTY_SIZE].species != SPECIES_NONE)
                    AnimateSelectedPartyIcon(sPartyMenuBoxes[i].monSpriteId, 0, FALSE);
            }
            PlaySE(SE_M_HARDEN); // The Harden SE plays once the partners party mons have slid on screen
            gTasks[taskId].func = Task_WaitAfterMultiPartnerPartySlideIn;
        }
    }
}

static void Task_WaitAfterMultiPartnerPartySlideIn(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    // data[0] used as a timer afterwards rather than the x pos
    if (FollowerNPCIsBattlePartner()) {
        if (++data[0] == 128)
            Task_ClosePartyMenu(taskId);
    }
    else if (++data[0] == 256)
        Task_ClosePartyMenu(taskId);
}

static void MoveMultiPartyMenuBoxSprite(u8 spriteId, s16 x)
{
    if (x >= 0)
        gSprites[spriteId].x2 = x;
}

static void SlideMultiPartyMenuBoxSpritesOneStep(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 i;

    for (i = MULTI_PARTY_SIZE; i < PARTY_SIZE; i++)
    {
        if (gMultiPartnerParty[i - MULTI_PARTY_SIZE].species != SPECIES_NONE)
        {
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].monSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].itemSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].pokeballSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].statusSpriteId, tXPos - 8);
        }
    }
    ChangeBgX(2, 0x800, BG_COORD_ADD);
}

#undef tXpos

void ChooseMonForDaycare(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_DAYCARE, IsInEliteFourArea() ? PARTY_LAYOUT_SINGLE : PARTY_LAYOUT_SINGLE_PC, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON_2, Task_HandleChooseMonInput, BufferMonSelection);
}

static void UNUSED ChoosePartyMonByMenuType(u8 menuType)
{
    gFieldCallback2 = CB2_FadeFromPartyMenu;
    InitPartyMenu(menuType, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_AND_CLOSE, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToField);
}

static void BufferMonSelection(void)
{
    gSpecialVar_0x8004 = GetCursorSelectionMonId();
    gFieldCallback2 = CB2_FadeFromPartyMenu;
    SetMainCallback2(CB2_ReturnToField);
}

bool8 CB2_FadeFromPartyMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_PartyMenuWaitForFade, 10);
    return TRUE;
}

static void Task_PartyMenuWaitForFade(u8 taskId)
{
    if (IsWeatherNotFadingIn())
    {
        DestroyTask(taskId);
        UnlockPlayerFieldControls();
        ScriptContext_Enable();
    }
}

void ChooseContestMon(void)
{
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_ChooseContestMon, 10);
}

static void Task_ChooseContestMon(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        InitPartyMenu(PARTY_MENU_TYPE_CONTEST, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_AND_CLOSE, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ChooseContestMon);
        DestroyTask(taskId);
    }
}

static void CB2_ChooseContestMon(void)
{
    gContestMonPartyIndex = GetCursorSelectionMonId();
    if (gContestMonPartyIndex >= PARTY_SIZE)
        gContestMonPartyIndex = PARTY_NOTHING_CHOSEN;
    gSpecialVar_0x8004 = gContestMonPartyIndex;
    gFieldCallback2 = CB2_FadeFromPartyMenu;
    SetMainCallback2(CB2_ReturnToField);
}

// Used as a script special for showing a party mon to various npcs (e.g. in-game trades, move deleter)
void ChoosePartyMon(void)
{
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_ChoosePartyMon, 10);
}

static void Task_ChoosePartyMon(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        InitPartyMenu(PARTY_MENU_TYPE_CHOOSE_MON, IsInEliteFourArea() ? PARTY_LAYOUT_SINGLE : PARTY_LAYOUT_SINGLE_PC, PARTY_ACTION_CHOOSE_AND_CLOSE, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, BufferMonSelection);
        DestroyTask(taskId);
    }
}

void ChooseMonForMoveRelearner(void)
{
    gRelearnMode = RELEARN_MODE_SCRIPT;
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_ChooseMonForMoveRelearner, 10);
}

static void Task_ChooseMonForMoveRelearner(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        InitPartyMenu(PARTY_MENU_TYPE_MOVE_RELEARNER, IsInEliteFourArea() ? PARTY_LAYOUT_SINGLE : PARTY_LAYOUT_SINGLE_PC, PARTY_ACTION_CHOOSE_AND_CLOSE, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ChooseMonForMoveRelearner);
        DestroyTask(taskId);
    }
}

static void SetMoveRelearnerHasMovesVar(struct Pokemon *mon)
{
    switch(gMoveRelearnerState)
    {
    case MOVE_RELEARNER_EGG_MOVES:
        gSpecialVar_0x8005 = HasRelearnerEggMoves(mon);
        break;
    case MOVE_RELEARNER_TM_MOVES:
        gSpecialVar_0x8005 = HasRelearnerTMMoves(mon);
        break;
    case MOVE_RELEARNER_TUTOR_MOVES:
        gSpecialVar_0x8005 = HasRelearnerTutorMoves(mon);
        break;
    default:
        gSpecialVar_0x8005 = HasRelearnerLevelUpMoves(mon);
        break;
    }
}

static void CB2_ChooseMonForMoveRelearner(void)
{
    struct Pokemon tempMon;

    gSpecialVar_0x8004 = GetCursorSelectionMonId();
    if (gSpecialVar_0x8004 < PARTY_SIZE || IsPcSlot(gSpecialVar_0x8004))
    {
        if (IsPcSlot(gSpecialVar_0x8004))
        {
            u8 boxPos = GetPcSlotBoxPosition(gSpecialVar_0x8004);
            if (boxPos != 0xFF)
            {
                BoxMonToMon(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], &tempMon);
                SetMoveRelearnerHasMovesVar(&tempMon);
            }
            else
            {
                gSpecialVar_0x8005 = FALSE;
            }
        }
        else
        {
            SetMoveRelearnerHasMovesVar(&gPlayerParty[gSpecialVar_0x8004]);
        }
    }
    else
    {
        gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    }
    gFieldCallback2 = CB2_FadeFromPartyMenu;
    SetMainCallback2(CB2_ReturnToField);
}

void DoBattlePyramidMonsHaveHeldItem(void)
{
    u8 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) != ITEM_NONE)
        {
            gSpecialVar_Result = TRUE;
            break;
        }
    }
}

// Can be called if the Battle Pyramid Bag is full on exiting and at least one party mon still has held items
// The player can then select to toss items from the bag or take/toss held items from the party
void BattlePyramidChooseMonHeldItems(void)
{
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_BattlePyramidChooseMonHeldItems, 10);
}

static void Task_BattlePyramidChooseMonHeldItems(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        InitPartyMenu(PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, BufferMonSelection);
        DestroyTask(taskId);
    }
}

void MoveDeleterChooseMoveToForget(void)
{
    ShowPokemonSummaryScreen(SUMMARY_MODE_SELECT_MOVE, gPlayerParty, gSpecialVar_0x8004, gPlayerPartyCount - 1, CB2_ReturnToField);
    gFieldCallback = FieldCB_ContinueScriptHandleMusic;
}

void GetNumMovesSelectedMonHas(void)
{
    u8 i;

    gSpecialVar_Result = 0;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_MOVE1 + i) != MOVE_NONE)
            gSpecialVar_Result++;
    }
}

void BufferMoveDeleterNicknameAndMove(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u16 move = GetMonData(mon, MON_DATA_MOVE1 + gSpecialVar_0x8005);

    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetMoveName(move));
}

void MoveDeleterForgetMove(void)
{
    u16 i;

    SetMonMoveSlot(&gPlayerParty[gSpecialVar_0x8004], MOVE_NONE, gSpecialVar_0x8005);
    RemoveMonPPBonus(&gPlayerParty[gSpecialVar_0x8004], gSpecialVar_0x8005);
    for (i = gSpecialVar_0x8005; i < MAX_MON_MOVES - 1; i++)
        ShiftMoveSlot(&gPlayerParty[gSpecialVar_0x8004], i, i + 1);
}

static void ShiftMoveSlot(struct Pokemon *mon, u8 slotTo, u8 slotFrom)
{
    u16 move1 = GetMonData(mon, MON_DATA_MOVE1 + slotTo);
    u16 move0 = GetMonData(mon, MON_DATA_MOVE1 + slotFrom);
    u8 pp1 = GetMonData(mon, MON_DATA_PP1 + slotTo);
    u8 pp0 = GetMonData(mon, MON_DATA_PP1 + slotFrom);
    u8 ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
    u8 ppBonusMask1 = gPPUpGetMask[slotTo];
    u8 ppBonusMove1 = (ppBonuses & ppBonusMask1) >> (slotTo * 2);
    u8 ppBonusMask2 = gPPUpGetMask[slotFrom];
    u8 ppBonusMove2 = (ppBonuses & ppBonusMask2) >> (slotFrom * 2);
    ppBonuses &= ~ppBonusMask1;
    ppBonuses &= ~ppBonusMask2;
    ppBonuses |= (ppBonusMove1 << (slotFrom * 2)) + (ppBonusMove2 << (slotTo * 2));
    SetMonData(mon, MON_DATA_MOVE1 + slotTo, &move0);
    SetMonData(mon, MON_DATA_MOVE1 + slotFrom, &move1);
    SetMonData(mon, MON_DATA_PP1 + slotTo, &pp0);
    SetMonData(mon, MON_DATA_PP1 + slotFrom, &pp1);
    SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);
}

void IsSelectedMonEgg(void)
{
    u32 slot = gSpecialVar_0x8004;

    gSpecialVar_Result = FALSE;

    if (IsPcSlot(slot))
    {
        u8 boxPos = GetPcSlotBoxPosition(slot);
        if (boxPos != 0xFF
            && GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], MON_DATA_IS_EGG))
        {
            gSpecialVar_Result = TRUE;
        }
    }
    else if (slot < gPlayerPartyCount
             && GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = TRUE;
    }
}

void IsLastMonThatKnowsSurf(void)
{
    u16 move;
    u32 i, j;

    gSpecialVar_Result = FALSE;
    move = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_MOVE1 + gSpecialVar_0x8005);
    if (move == MOVE_SURF)
    {
        for (i = 0; i < CalculatePlayerPartyCount(); i++)
        {
            if (i != gSpecialVar_0x8004)
            {
                for (j = 0; j < MAX_MON_MOVES; j++)
                {
                    if (GetMonData(&gPlayerParty[i], MON_DATA_MOVE1 + j) == MOVE_SURF)
                        return;
                }
            }
        }
        if (AnyStorageMonWithMove(move) != TRUE)
            gSpecialVar_Result = !P_CAN_FORGET_HIDDEN_MOVE;
    }
}

static const u16 sSketchMovePool[] = {
    MOVE_ACID_SPRAY,
    MOVE_BEAK_BLAST,
    MOVE_BOOMBURST,
    //MOVE_BUG_BITE,
    MOVE_CEASELESS_EDGE,
    MOVE_CHARM,
    MOVE_DECORATE,
    MOVE_DESTINY_BOND,
    MOVE_DRACO_METEOR,
    MOVE_DOODLE,
    MOVE_EERIE_IMPULSE,
    MOVE_ELECTROWEB,
    MOVE_ENDEAVOR,
    MOVE_EXPLOSION,
    MOVE_FEATHER_DANCE,
    MOVE_FISSURE,
    MOVE_FOUL_PLAY,
    MOVE_GIGATON_HAMMER,
    MOVE_GLARE,
    MOVE_KINGS_SHIELD,
    MOVE_LEECH_SEED,
    MOVE_LIGHT_SCREEN,
    //MOVE_MAT_BLOCK,
    MOVE_MILK_DRINK,
    MOVE_NIGHT_DAZE,
    MOVE_OBSTRUCT,
    MOVE_PARTING_SHOT,
    MOVE_PAY_DAY,
    MOVE_PERISH_SONG,
    MOVE_POWDER,
    MOVE_RAIN_DANCE,
    MOVE_REFLECT,
    MOVE_SHEER_COLD,
    MOVE_SNARL,
    MOVE_SPIKY_SHIELD,
    MOVE_SPORE,
    MOVE_RAPID_SPIN,
    MOVE_STICKY_WEB,
    MOVE_STONE_AXE,
    MOVE_STRENGTH_SAP,
    MOVE_SYRUP_BOMB,
    MOVE_SUNNY_DAY,
    MOVE_SUPER_FANG,
    MOVE_TAIL_SLAP,
    MOVE_TAILWIND,
    MOVE_TAUNT,
    MOVE_TELEPORT,
    MOVE_TOXIC_SPIKES,
    MOVE_VOLT_SWITCH,
    MOVE_WATER_SPOUT,
    MOVE_WILL_O_WISP,
    MOVE_U_TURN,
};

// Define the ability pool for Doodle
static const u16 sDoodleAbilityPool[] = {
    ABILITY_DRIZZLE,
    ABILITY_DROUGHT,
    ABILITY_DRY_SKIN,
    ABILITY_EFFECT_SPORE,
    ABILITY_FLASH_FIRE,
    ABILITY_FLUFFY,
    ABILITY_LEVITATE,
    ABILITY_ILLUSION,
    ABILITY_INTIMIDATE,
    ABILITY_PROTEAN,
    ABILITY_PERISH_BODY,
    ABILITY_PIXILATE,
    ABILITY_REFRIGERATE,
    ABILITY_REGENERATOR,
    ABILITY_SAP_SIPPER,
    ABILITY_SEED_SOWER,
    ABILITY_SHEER_FORCE,
    ABILITY_STURDY,
    ABILITY_TOUGH_CLAWS,
    ABILITY_VOLT_ABSORB,
};

#define DOODLE_MENU_ABILITIES 4

// Task to initialize the Doodle ability selection menu
static void Task_InitDoodleAbilityMenu(u8 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);

    // Use a smaller window for the "Doodle which ability?" prompt
    sPartyMenuInternal->windowId[1] = AddWindow(&sDoWhatWithMonMsgWindowTemplate);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[1], FALSE, 0x4F, 13);
    AddTextPrinterParameterized(sPartyMenuInternal->windowId[1], FONT_NORMAL, gText_DoodleWhichAbility, 0, 1, TEXT_SKIP_DRAW, NULL);
    PutWindowTilemap(sPartyMenuInternal->windowId[1]);
    CopyWindowToVram(sPartyMenuInternal->windowId[1], COPYWIN_GFX);

    sPartyMenuInternal->windowId[0] = DisplaySelectionWindow(SELECTWINDOW_MOVES);

    // Generate 4 unique random abilities from the pool
    for (u8 i = 0; i < DOODLE_MENU_ABILITIES; i++)
    {
        bool32 unique;
        do
        {
            unique = TRUE;
            sPartyMenuInternal->data[i] = sDoodleAbilityPool[Random() % ARRAY_COUNT(sDoodleAbilityPool)];

            if (GetMonAbility(&gPlayerParty[gPartyMenu.slotId]) == sPartyMenuInternal->data[i])
            {
                unique = FALSE;
                continue;
            }

            for (u8 j = 0; j < i; j++)
            {
                if (sPartyMenuInternal->data[j] == sPartyMenuInternal->data[i])
                {
                    unique = FALSE;
                    break;
                }
            }
        } while (!unique);
        AddTextPrinterParameterized(sPartyMenuInternal->windowId[0], FONT_NORMAL, gAbilitiesInfo[sPartyMenuInternal->data[i]].name, 8, (i * 16) + 1, TEXT_SKIP_DRAW, NULL);
    }
    InitMenuInUpperLeftCornerNormal(sPartyMenuInternal->windowId[0], DOODLE_MENU_ABILITIES, 0);
    ScheduleBgCopyTilemapToVram(2);

    gTasks[taskId].func = Task_HandleDoodleAbilityInput_Loop;
}

static void Task_HandleDoodleAbilityInput_Loop(u8 taskId)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_B_PRESSED:
        // B button does nothing
        break;
    default: // A button pressed
        {
            s16 chosenAbilityIndex = input;
            u16 chosenAbility = sPartyMenuInternal->data[chosenAbilityIndex];

            // Update the Pokémon's ability
            SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_ABILITY, &chosenAbility);

            // Delete Doodle move
            {
                struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
                DeleteMove(mon, MOVE_DOODLE);
            }

            // Notify the player
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_AbilityChanged);

            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);

            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        break;
    }
}

#define SKETCH_MENU_MOVES 4
#define SKETCH_DECORATE_MAX_BOOST 15

static void Task_HandleSketchMoveInput_Loop(u8 taskId);

static u8 GetSketchDecorateBoost(struct Pokemon *mon)
{
    u8 boost = GetMonData(mon, MON_DATA_SKETCH_DECORATE_BOOST, NULL);
    if (boost > SKETCH_DECORATE_MAX_BOOST)
        boost = SKETCH_DECORATE_MAX_BOOST;
    return boost;
}

static bool32 IsSketchMoveAvailable(struct Pokemon *mon, u16 move, bool32 decorateLearned)
{
    if (move == MOVE_DECORATE && decorateLearned)
        return FALSE;
    return !MonKnowsMove(mon, move);
}

static void Task_InitSketchMoveMenu(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    bool32 decorateLearned = GetMonData(mon, MON_DATA_SKETCH_DECORATE_LEARNED, NULL);
    bool32 decorateEligible = FALSE;
    bool32 includeDecorate = FALSE;
    bool32 excludeDecorateFromDraws = FALSE;
    u16 poolCount = 0;
    u8 chosenCount = 0;
    u8 i;
    u8 slot;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);

    struct WindowTemplate promptWindow = sDoWhatWithMonMsgWindowTemplate;
    struct WindowTemplate moveWindow = sMoveSelectWindowTemplate;
    promptWindow.width -= 2;
    moveWindow.tilemapLeft -= 2;
    moveWindow.width += 2;

    sPartyMenuInternal->windowId[1] = AddWindow(&promptWindow);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[1], FALSE, 0x4F, 13);
    u32 promptFont = GetFontIdToFit(gText_SketchWhichMove, FONT_NORMAL, 0, promptWindow.width * 8);
    AddTextPrinterParameterized(sPartyMenuInternal->windowId[1], promptFont, gText_SketchWhichMove, 0, 1, TEXT_SKIP_DRAW, NULL);
    PutWindowTilemap(sPartyMenuInternal->windowId[1]);
    CopyWindowToVram(sPartyMenuInternal->windowId[1], COPYWIN_GFX);

    sPartyMenuInternal->windowId[0] = AddWindow(&moveWindow);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[0], FALSE, 0x4F, 13);

    // Count the eligible moves. Decorate starts with the same 4-in-N chance as
    // every other move, and that chance doubles after each Sketch use.
    for (i = 0; i < ARRAY_COUNT(sSketchMovePool); i++)
    {
        u16 move = sSketchMovePool[i];
        if (!IsSketchMoveAvailable(mon, move, decorateLearned))
            continue;
        poolCount++;
        if (move == MOVE_DECORATE)
            decorateEligible = TRUE;
    }

    // On the first Sketch, Decorate is just another pool move, so let the
    // ordinary uniform draw handle it. After that, decide its inclusion
    // directly at 4x, 8x, 16x... the normal chance.
    if (decorateEligible && poolCount != 0 && GetSketchDecorateBoost(mon) != 0)
    {
        u32 chance = (u32)SKETCH_MENU_MOVES << GetSketchDecorateBoost(mon);
        if (chance > poolCount)
            chance = poolCount;
        includeDecorate = (Random() % poolCount) < chance;
        excludeDecorateFromDraws = TRUE;
    }

    if (includeDecorate)
    {
        sPartyMenuInternal->data[chosenCount] = MOVE_DECORATE;
        AddTextPrinterParameterized(sPartyMenuInternal->windowId[0], FONT_NORMAL, GetMoveName(MOVE_DECORATE), 8, (chosenCount * 16) + 1, TEXT_SKIP_DRAW, NULL);
        chosenCount++;
    }

    // Generate the remaining unique random moves from the pool. Once Decorate
    // has been given its boosted inclusion roll, exclude it from the ordinary
    // draws so its chance stays exactly at that value.
    for (slot = chosenCount; slot < SKETCH_MENU_MOVES; slot++)
    {
        bool32 unique;
        do
        {
            u16 move = sSketchMovePool[Random() % ARRAY_COUNT(sSketchMovePool)];

            unique = TRUE;
            if ((excludeDecorateFromDraws && move == MOVE_DECORATE) || !IsSketchMoveAvailable(mon, move, decorateLearned))
            {
                unique = FALSE;
                continue;
            }

            for (i = 0; i < chosenCount; i++)
            {
                if (sPartyMenuInternal->data[i] == move)
                {
                    unique = FALSE;
                    break;
                }
            }

            if (unique)
                sPartyMenuInternal->data[slot] = move;
        } while (!unique);
        AddTextPrinterParameterized(sPartyMenuInternal->windowId[0], FONT_NORMAL, GetMoveName(sPartyMenuInternal->data[slot]), 8, (slot * 16) + 1, TEXT_SKIP_DRAW, NULL);
        chosenCount++;
    }

    InitMenuInUpperLeftCornerNormal(sPartyMenuInternal->windowId[0], SKETCH_MENU_MOVES, 0);
    ScheduleBgCopyTilemapToVram(2);

    gTasks[taskId].func = Task_HandleSketchMoveInput_Loop;
}

static void Task_AnimateSketchFormChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (IsPartyMenuTextPrinterActive())
        return;

    StartPartyMonFormChangeAnimation(taskId, GetMonData(mon, MON_DATA_SPECIES), Task_DoLearnedMoveFanfareAfterText);
}

static void Task_HandleSketchMoveInput_Loop(u8 taskId)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_B_PRESSED:
        // B button does nothing
        break;
    default: // A button pressed
        {
            s16 chosenMove = input;
            u8 i;
            u16 species = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES);
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                if (GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MOVE1 + i) == MOVE_SKETCH)
                {
                    sPartyMenuInternal->data[5] = i;
                    break;
                }
            }
            SetMonMoveSlot(&gPlayerParty[gPartyMenu.slotId], sPartyMenuInternal->data[chosenMove], sPartyMenuInternal->data[5]);

            {
                u8 boost = GetSketchDecorateBoost(&gPlayerParty[gPartyMenu.slotId]);
                if (boost < SKETCH_DECORATE_MAX_BOOST)
                {
                    boost++;
                    SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SKETCH_DECORATE_BOOST, &boost);
                }
            }

            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            StringCopy(gStringVar2, GetMoveName(sPartyMenuInternal->data[chosenMove]));
            StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            if (GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) != species)
                gTasks[taskId].func = Task_AnimateSketchFormChange;
            else
                gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
        }
        break;
    }
}

static void CursorCb_Evolution(u8 taskId)

{

    bool32 canStopEvo = TRUE;
    u16 targetSpecies = GetEvolutionTargetSpecies(&gPlayerParty[gPartyMenu.slotId], EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO);

    PlaySE(SE_SELECT);
    if (targetSpecies != SPECIES_NONE)
    {
        gPartyMenu.exitCallback = CB2_ReturnToPartyMenuFromFlyMap;
        PartyMenuTryEvolution(taskId);
    }
    else
    {
        DisplayPartyMenuMessage(gText_WontHaveEffect, FALSE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void Task_HealPokemon(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 status = GetMonData(mon, MON_DATA_STATUS);
    u32 statusNone = STATUS1_NONE;

    // Heal status and PP after HP animation
    if (status != STATUS1_NONE)
    {
        bool8 hadStatus = TRUE;
        SetMonData(mon, MON_DATA_STATUS, &statusNone);
        SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        if (hadStatus && gSprites[sPartyMenuBoxes[gPartyMenu.slotId].statusSpriteId].invisible)
            DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    }
    MonRestorePP(mon);

    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void CursorCb_Heal(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 hp = GetMonData(mon, MON_DATA_HP);
    u16 maxHp = GetMonData(mon, MON_DATA_MAX_HP);

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PlaySE(SE_USE_ITEM);

    if (hp < maxHp)
    {
        PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, maxHp - hp, Task_HealPokemon);
    }
    else
    {
        // Mon is at full HP, but has status or needs PP. Skip HP animation.
        Task_HealPokemon(taskId);
    }
}

static void CursorCb_ChangeLevelUpMoves(u8 taskId)
{
    PlaySE(SE_SELECT);
	gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
    gRelearnMode = RELEARN_MODE_PARTY_MENU;
    gLastViewedMonIndex = gPartyMenu.slotId;
    gSpecialVar_0x8004 = gLastViewedMonIndex;
    TeachMoveRelearnerMove();
    Task_ClosePartyMenu(taskId);
}

static void CursorCb_ChangeEggMoves(u8 taskId)
{
    PlaySE(SE_SELECT);
	gMoveRelearnerState = MOVE_RELEARNER_EGG_MOVES;
    gRelearnMode = RELEARN_MODE_PARTY_MENU;
    gLastViewedMonIndex = gPartyMenu.slotId;
    gSpecialVar_0x8004 = gLastViewedMonIndex;
    TeachMoveRelearnerMove();
    Task_ClosePartyMenu(taskId);
}

static void CursorCb_ChangeTMMoves(u8 taskId)
{
    PlaySE(SE_SELECT);
	gMoveRelearnerState = MOVE_RELEARNER_TM_MOVES;
    gRelearnMode = RELEARN_MODE_PARTY_MENU;
    gLastViewedMonIndex = gPartyMenu.slotId;
    gSpecialVar_0x8004 = gLastViewedMonIndex;
    TeachMoveRelearnerMove();
    Task_ClosePartyMenu(taskId);
}

static void CursorCb_ChangeTutorMoves(u8 taskId)
{
    PlaySE(SE_SELECT);
	gMoveRelearnerState = MOVE_RELEARNER_TUTOR_MOVES;
    gRelearnMode = RELEARN_MODE_PARTY_MENU;
    gLastViewedMonIndex = gPartyMenu.slotId;
    gSpecialVar_0x8004 = gLastViewedMonIndex;
    TeachMoveRelearnerMove();
    Task_ClosePartyMenu(taskId);
}

static void CursorCb_LearnMovesSubMenu(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MOVES_SUB);
    DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

void CursorCb_MoveItemCallback(u8 taskId)
{
    u16 item1, item2;
    u8 buffer[100];
    struct BoxPokemon *boxMon = NULL;

    if (gPaletteFade.active || MenuHelpers_ShouldWaitForLinkRecv())
        return;

    switch (PartyMenuButtonHandler(&gPartyMenu.slotId2))
    {
    case 2:     // User hit B or A while on Cancel
        HandleChooseMonCancel(taskId, &gPartyMenu.slotId2);
        break;
    case 1:     // User hit A on a Pokemon
        // Pokemon can't give away items to eggs or themselves
        if (gPartyMenu.slotId == gPartyMenu.slotId2)
        {
            PlaySE(SE_FAILURE);
            return;
        }
        if (IsPcSlot(gPartyMenu.slotId))
        {
            // Source is a PC box slot
            u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
            if (boxPos == 0xFF)
            {
                PlaySE(SE_FAILURE);
                return;
            }
            boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];
            if (GetBoxMonData(boxMon, MON_DATA_IS_EGG))
            {
                PlaySE(SE_FAILURE);
                return;
            }

            // look up held items
            item1 = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);

            if (IsPcSlot(gPartyMenu.slotId2))
            {
                // swap between two PC box slots
                u8 destBoxPos = GetPcSlotBoxPosition(gPartyMenu.slotId2);
                if (destBoxPos == 0xFF || GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][destBoxPos], MON_DATA_IS_EGG))
                {
                    PlaySE(SE_FAILURE);
                    return;
                }
                item2 = GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][destBoxPos], MON_DATA_HELD_ITEM);

                SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &item2);
                SetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][destBoxPos], MON_DATA_HELD_ITEM, &item1);

                UpdatePartyMonHeldItemSpritePC(boxMon, &sPartyMenuBoxes[gPartyMenu.slotId]);
                UpdatePartyMonHeldItemSpritePC(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][destBoxPos], &sPartyMenuBoxes[gPartyMenu.slotId2]);
            }
            else
            {
                // swap a PC box slot with a party slot
                if (GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_IS_EGG))
                {
                    PlaySE(SE_FAILURE);
                    return;
                }
                item2 = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM);

                SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &item2);
                SetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM, &item1);

                TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId2], gPartyMenu.slotId2);

                UpdatePartyMonHeldItemSpritePC(boxMon, &sPartyMenuBoxes[gPartyMenu.slotId]);
                UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId2], &sPartyMenuBoxes[gPartyMenu.slotId2]);
            }
        }
        else if (IsPcSlot(gPartyMenu.slotId2))
        {
            u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId2);
            if (boxPos == 0xFF || GetBoxMonData(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos], MON_DATA_IS_EGG))
            {
                PlaySE(SE_FAILURE);
                return;
            }
            boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];

            // look up held items
            item1 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
            item2 = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);

            // swap the held items
            SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM, &item2);
            SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &item1);

            TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.slotId);

            // update the held item icons
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
            UpdatePartyMonHeldItemSpritePC(boxMon, &sPartyMenuBoxes[gPartyMenu.slotId2]);
        }
        else
        {
            // Pokemon can't give away items to eggs
            if (GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_IS_EGG))
            {
                PlaySE(SE_FAILURE);
                return;
            }

            // look up held items
            item1 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
            item2 = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM);

            // swap the held items
            SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM, &item2);
            SetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM, &item1);

            TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.slotId);
            TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId2], gPartyMenu.slotId2);

            // update the held item icons
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId2], &sPartyMenuBoxes[gPartyMenu.slotId2]);
        }

        PlaySE(SE_SELECT);
        gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;

        // create the string describing the move
        if (item2 == ITEM_NONE)
        {
            if (IsPcSlot(gPartyMenu.slotId2))
                GetDisplayNameBox(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][GetPcSlotBoxPosition(gPartyMenu.slotId2)], gStringVar1);
            else
                GetDisplayName(&gPlayerParty[gPartyMenu.slotId2], gStringVar1);
            CopyItemName(item1, gStringVar2);
            StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
        }
        else
        {
            if (IsPcSlot(gPartyMenu.slotId))
                GetDisplayNameBox(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][GetPcSlotBoxPosition(gPartyMenu.slotId)], gStringVar1);
            else
                GetDisplayName(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            CopyItemName(item1, gStringVar2);
            StringExpandPlaceholders(buffer, gText_XsYAnd);

            StringAppend(buffer, gText_XsYWereSwapped);
            if (IsPcSlot(gPartyMenu.slotId2))
                GetDisplayNameBox(&gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][GetPcSlotBoxPosition(gPartyMenu.slotId2)], gStringVar1);
            else
                GetDisplayName(&gPlayerParty[gPartyMenu.slotId2], gStringVar1);
            CopyItemName(item2, gStringVar2);
            StringExpandPlaceholders(gStringVar4, buffer);
        }

        // display the string
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        // update colors of selected boxes
        AnimatePartySlot(gPartyMenu.slotId2, 0);
        AnimatePartySlot(gPartyMenu.slotId, 1);

        // return to the main party menu
        ScheduleBgCopyTilemapToVram(2);
        if (IsPcSlot(gPartyMenu.slotId))
            gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
        else
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        break;
    }
}

void CursorCb_MoveItem(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    PlaySE(SE_SELECT);

    // delete old windows
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);

    // If the bottom-left is showing berries, swap it back to the PC box mons
    // so the moved item can only be given to a Pokemon, never a berry.
    if (sBerryMode && !sPartyMenuBerriesOnly)
    {
        sPendingMoveAfterBerryExit = TRUE;
        gTasks[taskId].func = Task_HandleChooseMonInput;
        ToggleBerryMode(taskId);
        return;
    }

    if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
    {
        gPartyMenu.action = PARTY_ACTION_SWITCH;

        // show "Move item to where" in bottom left
        DisplayPartyMenuStdMessage(PARTY_MSG_MOVE_ITEM_WHERE);
        // update color of first selected box
        AnimatePartySlot(gPartyMenu.slotId, 1);

        // set up callback
        gPartyMenu.slotId2 = gPartyMenu.slotId;
        gTasks[taskId].func = CursorCb_MoveItemCallback;
    }
    else
    {
        // create and display string about lack of hold item
        GetDisplayName(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

// Like CursorCb_MoveItem, but for PC box slots. Its target callback
// (CursorCb_MoveItemCallback) handles both party and PC destinations.
static void CursorCb_MoveItemPC(u8 taskId)
{
    u8 boxPos = GetPcSlotBoxPosition(gPartyMenu.slotId);
    struct BoxPokemon *boxMon;
    u16 item;

    PlaySE(SE_SELECT);

    // delete old windows
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);

    // If the bottom-left is showing berries, swap it back to the PC box mons
    // so the moved item can only be given to a Pokemon, never a berry.
    if (sBerryMode && !sPartyMenuBerriesOnly)
    {
        sPendingMoveAfterBerryExit = TRUE;
        gTasks[taskId].func = Task_HandleChooseMonInput;
        ToggleBerryMode(taskId);
        return;
    }

    // An empty slot has no item menu, so a position should always exist here.
    if (boxPos == 0xFF)
        return;

    boxMon = &gPokemonStoragePtr->boxes[PARTY_PC_BOX_ID][boxPos];
    item = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);

    if (item != ITEM_NONE)
    {
        gPartyMenu.action = PARTY_ACTION_SWITCH;

        // show "Move item to where" in bottom left
        DisplayPartyMenuStdMessage(PARTY_MSG_MOVE_ITEM_WHERE);
        // update color of first selected box
        AnimatePartySlot(gPartyMenu.slotId, 1);

        // set up callback (handles party and PC destinations)
        gPartyMenu.slotId2 = gPartyMenu.slotId;
        gTasks[taskId].func = CursorCb_MoveItemCallback;
    }
    else
    {
        // create and display string about lack of hold item
        GetDisplayNameBox(boxMon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSpritePC;
    }
}

static void FieldCallback_RockClimb(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    FieldEffectStart(FLDEFF_USE_ROCK_CLIMB);
}

static void Task_UpdateHeldItemSpritesAndReturn(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        u8 i;
        for (i = 0; i < gPlayerPartyCount; i++)
        {
            UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
        }
        TryRefreshBerryDisplay();
        Task_ReturnToChooseMonAfterText(taskId);
    }
}

// Like the above, but ends by waiting for the player to dismiss a small-box
// notice instead of a full-width message.
static void Task_UpdateHeldItemSpritesAndAwaitNoticeDismiss(u8 taskId)
{
    u8 i;
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
    }
    TryRefreshBerryDisplay();
    gTasks[taskId].func = Task_AfterBerryGiveNotice;
}

static void CursorCb_Clear(u8 taskId)
{
    u8 i;
    u16 item;
    bool8 bagFull = FALSE;
    bool8 itemTaken = FALSE;

    PlaySE(SE_SELECT);
    
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
        if (item != ITEM_NONE)
        {
            if (AddBagItem(item, 1) == TRUE)
            {
                u16 none = ITEM_NONE;
                SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &none);
                TryItemHoldFormChange(&gPlayerParty[i], i);
                itemTaken = TRUE;
            }
            else
            {
                bagFull = TRUE;
            }
        }
    }

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);

    if (itemTaken)
    {
        PlaySE(SE_USE_ITEM);
        if (bagFull)
        {
            DisplayPartyMenuMessage(sText_ItemsTakenBagFull, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_UpdateHeldItemSpritesAndReturn;
        }
        else
        {
            DisplayBerryNotice(sText_ItemsCleared);
            gTasks[taskId].func = Task_UpdateHeldItemSpritesAndAwaitNoticeDismiss;
        }
    }
    else if (bagFull)
    {
        DisplayPartyMenuMessage(sText_BagFull, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSpritesAndReturn;
    }
    else
    {
        DisplayPartyMenuMessage(sText_NoItemsHeld, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSpritesAndReturn;
    }
}

void ItemUseCB_BottleCap(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u16 item = gSpecialVar_ItemId;
    u32 i;
    u8 iv;

    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
    else
    {
        if (item == ITEM_GOLD_BOTTLE_CAP)
            iv = MAX_PER_STAT_IVS; // Sets all IVs to 31
        else if (item == ITEM_SILVER_BOTTLE_CAP)
            iv = 15; // Sets all IVs to 15
        else
            iv = 0; // Sets all IVs to 0

        for (i = 0; i < NUM_STATS; i++)
            SetMonData(mon, MON_DATA_HP_IV + i, &iv);

        CalculateMonStats(mon);

        // Update the UI to show new HP values
        DisplayPartyPokemonHPCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        DisplayPartyPokemonMaxHPCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        DisplayPartyPokemonHPBarCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);

        gPartyMenuUseExitCallback = TRUE;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(item, 1);

        GetMonNickname(mon, gStringVar1);
        if (item == ITEM_GOLD_BOTTLE_CAP)
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}'s potential was maximized!"));
        else if (item == ITEM_SILVER_BOTTLE_CAP)
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}'s potential was improved!"));
        else
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} became a total fool!"));

        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
}
