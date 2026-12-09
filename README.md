# Dungeons & Dragons - Dragon's Lair

A small text-based RPG made in C++ for an Object-Oriented Programming (OOP) school project.

## About the Game

In Dragon's Lair, you play as an adventurer trying to defeat different monsters and eventually slay an Adult Red Dragon.

You start with a basic weapon, some gold and a healing potion. By defeating monsters, you earn gold that can be used to buy better equipment.

## Features

- Turn-based combat with dice rolls
- Critical hits (Natural 20)
- Different enemies: Kobold, Hobgoblin and Adult Red Dragon
- Weapons and equipment upgrades
- Gold and healing potions
- Merchant shop
- Tavern to restore HP
- Escape mechanic during combat
- Character status overview

## OOP Concepts

This project demonstrates the following OOP principles:

- **Abstraction:** Shared combat functionality through Creature.
- **Encapsulation:** Private attributes with controlled access.
- **Inheritance:** Adventurer and Monster inherit from Creature.
- **Polymorphism:** Different monsters have their own attack damage.
- **Composition:** Adventurer contains a Weapon and AdventurerPouch.
- **Base Class:** Creature contains shared character functionality.
- **Abstract Base Class:** Creature uses a pure virtual function.
- **Virtual Functions:** The Adult Red Dragon reduces incoming damage.
- **Memory Management:** Smart pointers automatically manage monster objects.

A UML class diagram is included to show the relationships between the classes.

## How to Run

1. Download or clone the repository.
2. Open the project in Qt Creator or another C++ IDE.
3. Make sure C++17 is enabled.
4. Build and run the program.
5. Enter your character's name and start playing.

## Goal

Defeat all monsters, collect gold, upgrade your weapon and defeat the Adult Red Dragon to win the game.

## Technologies

- C++
- Object-Oriented Programming
- Qt Creator
- C++ Standard Library

## Author

Arne Palmans
