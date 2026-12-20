#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Weather Ball stays Fire-type under real weather if user has Mega Sol")
{
    u32 weatherMove;
    PARAMETRIZE { weatherMove = MOVE_RAIN_DANCE; }
    PARAMETRIZE { weatherMove = MOVE_SANDSTORM; }
    PARAMETRIZE { weatherMove = MOVE_SNOWSCAPE; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_WEATHER_BALL) == EFFECT_WEATHER_BALL);
        ASSUME(GetSpeciesType(SPECIES_BELDUM, 0) == TYPE_STEEL || GetSpeciesType(SPECIES_BELDUM, 1) == TYPE_STEEL);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
        OPPONENT(SPECIES_BELDUM);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
        TURN { MOVE(opponent, weatherMove); }
        TURN { MOVE(player, MOVE_WEATHER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, weatherMove, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WEATHER_BALL, player);
        MESSAGE("It's super effective!");
    }
}

SINGLE_BATTLE_TEST("Synthesis, Morning Sun and Moonlight recover 2/3 of the user's max HP if user has Mega Sol")
{
    u32 move;
    enum BattleMoveEffects effect;
    PARAMETRIZE { move = MOVE_SYNTHESIS;   effect = EFFECT_SYNTHESIS; }
    PARAMETRIZE { move = MOVE_MORNING_SUN; effect = EFFECT_MORNING_SUN; }
    PARAMETRIZE { move = MOVE_MOONLIGHT;   effect = EFFECT_MOONLIGHT; }

    GIVEN {
        WITH_CONFIG(CONFIG_TIME_OF_DAY_HEALING_MOVES, GEN_3);
        ASSUME(GetMoveEffect(move) == effect);
        PLAYER(SPECIES_MEGANIUM) { HP(1); MaxHP(300); Item(ITEM_MEGANIUMITE); Speed(999); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ABILITY_POPUP(player, ABILITY_MEGA_SOL);
        HP_BAR(player, damage: -(300 * 2 / 3));
    }
}

SINGLE_BATTLE_TEST("Mega Sol: Solar Beam does not need a charging turn if user has Mega Sol")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SOLAR_BEAM) == EFFECT_SOLAR_BEAM);
        ASSUME(GetMoveType(MOVE_SOLAR_BEAM) == TYPE_GRASS);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); Speed(999); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); MOVE(player, MOVE_SOLAR_BEAM, gimmick: GIMMICK_MEGA); }
        TURN { MOVE(player, MOVE_SOLAR_BEAM); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_MEGA_SOL);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SOLAR_BEAM, player);
        HP_BAR(opponent);
        // No ability pop-up while Sun is active
        NOT ABILITY_POPUP(player, ABILITY_MEGA_SOL);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SOLAR_BEAM, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Mega Sol prevents other weather based activations (Electro Shot)")
{
    GIVEN {
        ASSUME(GetMoveTwoTurnAttackWeather(MOVE_ELECTRO_SHOT) == B_WEATHER_RAIN);
        ASSUME(GetMoveEffect(MOVE_ELECTRO_SHOT) == EFFECT_TWO_TURNS_ATTACK);
        PLAYER(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRO_SHOT, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRO_SHOT, opponent);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Mega Sol prevents other weather based activations (Aurora Veil)")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_AURORA_VEIL) == EFFECT_AURORA_VEIL);
        PLAYER(SPECIES_ABOMASNOW) { Ability(ABILITY_SNOW_WARNING); }
        OPPONENT(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_AURORA_VEIL, gimmick: GIMMICK_MEGA); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_AURORA_VEIL, opponent);
    }
}

SINGLE_BATTLE_TEST("Mega Sol multiplies the power of Fire-type moves by 1.5x")
{
    s16 damage[2];

    GIVEN {
        ASSUME(GetMoveType(MOVE_EMBER) == TYPE_FIRE);
        ASSUME(GetMoveEffect(MOVE_SKILL_SWAP) == EFFECT_SKILL_SWAP);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_SKILL_SWAP); }
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &damage[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SKILL_SWAP, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &damage[1]);
    } THEN {
        EXPECT_MUL_EQ(damage[1], Q_4_12(1.5), damage[0]);
    }
}

SINGLE_BATTLE_TEST("Mega Sol halves the power of the user's Water-type moves")
{
    s16 damage[2];

    GIVEN {
        ASSUME(GetMoveType(MOVE_WATER_GUN) == TYPE_WATER);
        ASSUME(GetMoveEffect(MOVE_SKILL_SWAP) == EFFECT_SKILL_SWAP);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_SKILL_SWAP); }
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, player);
        HP_BAR(opponent, captureDamage: &damage[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SKILL_SWAP, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, player);
        HP_BAR(opponent, captureDamage: &damage[1]);
    } THEN {
        EXPECT_MUL_EQ(damage[1], Q_4_12(0.5), damage[0]);
    }
}

SINGLE_BATTLE_TEST("Mega Sol ignores Cloud Nine")
{
    s16 damage[2];
    u32 species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_GOLDUCK;  ability = ABILITY_CLOUD_NINE; }
    PARAMETRIZE { species = SPECIES_RAYQUAZA; ability = ABILITY_AIR_LOCK; }

    GIVEN {
        ASSUME(GetMoveType(MOVE_EMBER) == TYPE_FIRE);
        ASSUME(GetMoveEffect(MOVE_SKILL_SWAP) == EFFECT_SKILL_SWAP);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE);}
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_SKILL_SWAP); }
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &damage[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SKILL_SWAP, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &damage[1]);
    } THEN {
        EXPECT_MUL_EQ(damage[1], Q_4_12(1.5), damage[0]);
    }
}

SINGLE_BATTLE_TEST("Mega Sol lowers the user's Thunder and Hurricane accuracy to 50%")
{
    u32 move;
    PARAMETRIZE { move = MOVE_THUNDER; }
    PARAMETRIZE { move = MOVE_HURRICANE; }

    PASSES_RANDOMLY(50, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(move) == 70);
        ASSUME(MoveHas50AccuracyInSun(move) == TRUE);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Mega Sol lowers the user's Thunder and Hurricane accuracy to 50% in Rain")
{
    u32 move;
    PARAMETRIZE { move = MOVE_THUNDER; }
    PARAMETRIZE { move = MOVE_HURRICANE; }

    PASSES_RANDOMLY(50, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(move) == 70);
        ASSUME(MoveAlwaysHitsInRain(move) == TRUE);
        ASSUME(MoveHas50AccuracyInSun(move) == TRUE);
        PLAYER(SPECIES_PELIPPER) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
    } WHEN {
        TURN { MOVE(opponent, move, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Mega Sol: Growth increases Attack and Sp. Atk by 2 stages under Mega Sol (Gen 5+)")
{
    GIVEN {
        ASSUME(B_GROWTH_STAT_RAISE >= GEN_5);
        ASSUME(GetMoveEffect(MOVE_GROWTH) == EFFECT_GROWTH);
        PLAYER(SPECIES_MEGANIUM) { Item(ITEM_MEGANIUMITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        // Start below neutral so Emerald Blitz's stat cap leaves room for both stages.
        TURN { MOVE(opponent, MOVE_NOBLE_ROAR); }
        TURN { MOVE(player, MOVE_GROWTH, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_NOBLE_ROAR, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWTH, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}
