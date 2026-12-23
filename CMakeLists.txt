cmake_minimum_required(VERSION 4.2)
project(asylum-needed)

set(CMAKE_CXX_STANDARD 20)

add_executable(asylum-needed main.cpp
        entities/Player.cpp
        entities/Player.h
        player_classes/Schizophrenic.cpp
        player_classes/Schizophrenic.h
        entities/Entity.cpp
        entities/Entity.h
        entities/Enemy.cpp
        entities/Enemy.h
        enemy_classes/Nurse.cpp
        enemy_classes/Nurse.h
        Game.cpp
        Game.h
        player_classes/player_class_headers.h
        enemy_classes/enemy_class_headers.h
        combat/CombatContext.h
        combat/CombatContext.cpp
        map/Room.cpp
        map/Room.h
        map/Map.cpp
        map/Map.h
        combat/CombatResult.cpp
        combat/CombatResult.h
        status_effects/StatusEffect.cpp
        status_effects/StatusEffect.h
        items/Item.cpp
        items/Item.h
        enemy_classes/boss_classes/HeadNurse.cpp
        enemy_classes/boss_classes/HeadNurse.h)
