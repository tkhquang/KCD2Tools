# Changelog

All notable changes to the SoundFramework mod will be documented in this file.

## [1.5.0] - Voices for Stand-ins and Version Checks

- Game voices can now follow a stand-in or other object, even if it cannot speak.
- Stand-ins can move their mouths with the voice or keep their own animation.
- Other mods can now check which version of Sound Framework is running.

## [1.4.0] - Lip Sync for Mod Cutscenes

- New: mouths now move in mods' own cutscenes, in every language.
- New: `sfw_cutscene_actors` console command sets who speaks a cutscene line.
- Fixed: lines with no mouth animation now move the mouth in English too, including about 3,600 of the game's own.
- New: optional **Sound Framework Fixes** download for the game's own sound bugs. It works without the framework.
- Fixed (Sound Framework Fixes): sword draw and sheathe sounds no longer go silent after fighting someone with a mace or club.

## [1.3.0] - Volume Controls and Mod Compatibility

- New volume settings for conversation, bark and cutscene voices, mods' lines included.
- Packs can make chosen game sounds quieter or louder, such as every blacksmithing sound at once.
- Mods can search every voice line of the game with its text and speaker, so they need no list of their own.
- Fixed commands, voice lines and lip sync sometimes staying off for a whole session when another mod loaded at the same moment.
- Works with the KCD2 Lua runner and other mods that change the same game code, in any load order.
- Fixed a game sound that a pack replaces only near some characters sometimes staying silent elsewhere.
- The sound event log shows the volume an adjusted sound plays at.

## [1.2.0] - Game Sounds in Packs

- Packs can now play the game's own sounds at their own volume, pitch and position, without shipping any audio files.

## [1.1.1] - Lip Sync in Cutscenes

- With a voice dub, the characters who speak in a cutscene now move their lips with the dub instead of the English animation.
- When a cutscene line has no known speaker, the mouths the cutscene already moves follow the dub instead.

## [1.1.0] - Lip Sync for Voice Dubs

- With a voice dub that has no mouth animation of its own, characters' lips now follow the dub's voices instead of the English animation.
- Smiles, frowns and other expressions from the game's animation stay while the lips follow the dub.
- Only characters close enough for their faces to move get the new lips, so busy towns stay smooth.
- A new DubbedVoices setting turns this on automatically, always or never.

## [1.0.0] - Initial Release

- Mods can add sounds through an INI in their own SoundFramework folder and play them on the game's buses, in 3D or flat.
- Pack sounds can replace the game's sound events, everywhere or only for chosen entities.
- A replacement can wait for a later moment of the game's sound, such as a bow's release.
- A pack sound can play on top of the game's sound instead of replacing it.
- The debug log also shows the moments inside the game's sounds that a pack can wait for.
- NPCs can speak a pack's voice lines with a subtitle, a chat bubble or both.
- Pack voice lines can replace the game's own voice lines, by exact key or by pattern.
- Voice lines move the speaker's mouth: ADVANCED uses a small model trained on the game's own animation, BASIC follows the voice's loudness.
- Voice lines can hold a facial mood; eleven default moods ship, and packs can change them or add their own.
- Moods can be pushed further for extreme expressions, up to a safe limit for each mood.
- The mouth, mood and subtitle start with the line's sound and stop when the line is cut short.
- Loading a save stops the framework's voice lines and sounds.
- A conversation line takes over the speaker at once from a pack line.
- A pack line waits for the character to finish speaking instead of cutting the game's line off.
- The mouth pauses with the game, so it stays in step with the voice after menus.
- Recognizes the Steam, GOG and Game Pass versions of the game.
- Saving a pack or the settings INI applies it while playing.
- Ships as an ASI and as a KCSE plugin.

[1.5.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.5.0
[1.4.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.4.0
[1.3.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.3.0
[1.2.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.2.0
[1.1.1]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.1.1
[1.1.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.1.0
[1.0.0]: https://github.com/tkhquang/KCD2Tools/releases/tag/SoundFramework-v1.0.0
