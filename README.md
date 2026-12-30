<pre>

            __  ___      __              __       __
           /  |/  /_  __/ /_____ _____  / /______/ /
          / /|_/ / / / / __/ __ `/ __ \/ __/ ___/ /
         / /  / / /_/ / /_/ /_/ / / / / /_(__  )_/
        /_/  /_/\__,_/\__/\__,_/_/ /_/\__/____(_)

                     version 4.00a
             By: MajorWare and Eric Furrer
          Copyright (c) 2026 Elwynor Technologies
</pre>

## WHAT IS MUTANTS!?

 Mutants! is a real time multi-player role playing game.  The year is 2000 and
 later.  You control mutants of five classes (Thief, Priest, Wizard, Warrior
 and Mage), travel through time, fight monsters and each other, and try to
 become the most powerful and richest being on the planet.  There are no turns:
 whoever is fastest on the keyboard will reign.

## FEATURES

 - A large world spread across the centuries, reached by time travel
 - Monsters that wander, trade, fight each other and gain levels
 - Player owned stores, with security, taxes and theft
 - Spells, some of which need a component item
 - A high score list and an ANSI or RIP presentation
 - SysOp commands to build and maintain the world

## COMMANDS

 Type ? for help in the game, and HELP <topic> for details.  Some of the
 most used:

 NORTH SOUTH EAST WEST ..  Move
 LOOK, WHO, STAT  .......  See your surroundings and yourself
 GET, DROP, THROW  ......  Handle items
 WEAR, REMOVE, WIELD  ...  Use armor and weapons
 COMBAT [name]  .........  Fight a player or monster
 MEMORIZE, CAST  ........  Cast spells
 TRAVEL [year]  .........  Travel through time
 BUY, SELL, CONVERT  ....  Trade, or turn items into ions
 SAY, TELEPATH  .........  Talk

## CONFIGURATION (MJWMUTX.MSG)

 The security keys (who may play fully, and which SysOp commands each key
 allows) are in the Level 3 options.  Monster numbers and speed, store taxes,
 costs and other game settings are in the Level 4 options.

## INSTALLATION

 Unzip the Mutants! archive to your BBS server directory, add Mutants! to your
 menu, configure the MSG file to your liking, and start the BBS!

 The world, the players and the stores are kept in the MJWMUT*.DAT files.
 When upgrading, do not overwrite your own with the ones in the archive.

## GAME HISTORY

 Mutants! was written by Eric Furrer and published by MajorWare for The Major
 BBS, beginning in 1991.  Galacticomm acquired MajorWare and published version
 4.00 for Worldgroup in 1997.

 In 1998, Mutants! was among a set of modules acquired by Metropolis from
 Galacticomm.

 In 2026, Elwynor Technologies acquired Metropolis and ported the module to
 The Major BBS V10, Worldgroup 3.2 and Worldgroup 2.

 Version 4.00a corrects the message file: leaving the game showed the wrong
 text, and many other messages were shifted the same way.

## LICENSE

 This project is licensed under the AGPL v3. Please see the LICENSE file for
 more details.

## CONTRIBUTING

 We welcome contributions from the community. By contributing, you agree to the
 terms outlined in the CONTRIBUTING file.

## COMPILATION

 This is a Worldgroup 3.2 / Major BBS v10 module. It's compiled using Borland
 C/C++ 5.0 for Worldgroup 3.2. If you have a working Worldgroup 3.2 development
 kit, a simple "make -f MJWMUT" should do it! For Major BBS v10, import this
 project folder in the isv/ subtree of Visual Studio 2026, right click the
 project name and choose build! When ready to build for "release", ensure you
 are building for release.

 This module also supports cross-compilation to the DOS-based Worldgroup 2
 platform using Borland C/C++ 4.52 for DOS. Use the mkv2p.bat file in the
 dev kit to do this: mkv2p MJWMUT. The DOSDAT folder holds the DOS Btrieve
 data files for that platform; NTDAT holds the NT and V10 ones.

## PACKING UP

 The DIST folder includes all of the items that should be packaged up in a
 MJWMUT.ZIP. When unzipped in a Worldgroup 3.2 or Major BBS V10 installation
 folder, it "installs" the module.  MJWMUT.IXX is required at startup.

 The GALV3.DLL should not be included unless you're packaging for WG2 DOS.
