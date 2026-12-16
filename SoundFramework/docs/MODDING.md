# Making a Sound Pack

A sound pack is an ordinary KC:D 2 mod folder with a `SoundFramework` folder inside. Every `.ini` file in that folder is a pack. A pack can:

- add new sounds and play them from the console or in place of the game's own sounds;
- add voice lines that NPCs speak with subtitles, chat bubbles, lip movement and a facial mood;
- replace the game's own voice lines with yours;
- define moods (facial expressions) that any pack can use.

The framework reads the packs at startup and reads a pack again within a second of you saving it. Problems, such as a missing file or a misspelled key, are written to `KCD2_SoundFramework.log` with the INI file and line number.

Two complete example packs: [Stop Right There, Criminal Scum](../../CriminalScum/) replaces the arrest dialog with custom guard voice lines, and [Chiuuu! Mouth-Sound Bows](../../MouthSoundBows/) replaces bow and crossbow shots with a new sound, timed to the bow's release.

## Folder layout

```
Mods/
\-- my_mod/
    |-- mod.manifest                    (needed only when the mod has paks)
    |-- SoundFramework/
    |   |-- my_mod_sounds.ini           (a pack; any name ending in .ini)
    |   \-- bell_1.ogg                  (sound files, relative to the INI)
    \-- Localization/
        |-- english.pak                 (voice line recordings, see Voice lines)
        \-- English_xml.pak             (voice line text)
```

Sounds that are only played by the framework need no paks: their files sit loose beside the INI. Voice lines go through the game's own speech system, which only reads recordings from the localization paks, so a pack with voice lines needs a `mod.manifest` and paks like any other mod. Build paks with a packer that writes plain zip entries without timestamp fields, such as [kcd-pak-action](https://github.com/tkhquang/kcd-pak-action).

## Names and load order

Section names are case-insensitive and may contain letters, digits, `_`, `.` and `-`. Start them with your mod's name (`[my_mod_bell]`) so they don't clash with other packs.

Packs load in the order of `Mods/mod_order.txt`, then the remaining mods alphabetically, and within a mod by file name. When two packs define the same name, the later one wins and the log notes the override. The default moods (`KCD2_SoundFramework_moods.ini`, beside the framework) load before every pack.

## Sounds

```ini
[my_mod_bell]
Files = bell_1.ogg, bell_2.ogg          ; one is picked at random per play, never the same twice in a row
Bus = world
Space = 3d
Volume = 0.8
VolumeVariation = 0.1
PitchVariation = 0.05
MaxDistance = 60
```

| Key | Default | Meaning |
|---|---|---|
| `Files` (or `File`) | required, or `Events` | Comma-separated audio files, relative to the INI. WAV, OGG, MP3 and FLAC all work. |
| `Events` (or `Event`) | | Comma-separated game sound events played as further variants (see below). |
| `Bus` | `world` | The mixer bus, which decides the volume slider and whether the sound pauses with the game. An alias below, or a raw FMOD path starting with `bus:/`. |
| `Space` | `3d` | `3d` plays at a position in the world; `2d` plays flat, like interface sounds. |
| `Volume` | `1` | 0 to 4. |
| `VolumeVariation` | `0` | 0 to 1: each play scales the volume by a random factor between 1 minus this and 1. |
| `Pitch` | `1` | 0.25 to 4. |
| `PitchVariation` | `0` | 0 to 0.75: each play scales the pitch by a random factor within plus or minus this. |
| `MinDistance` | `2` | Metres within which the sound plays at full volume. |
| `MaxDistance` | `40` | Metres beyond which the sound is silent. |
| `Loop` | `false` | Loops until stopped. |
| `Stream` | `false` | Decodes while playing instead of loading the whole file first. Use it for long music or ambience. |
| `MaxInstances` | `8` | 1 to 64 copies may play at once; a new play stops the oldest one beyond this. |
| `Cooldown` | `0` | Seconds; plays requested sooner after the last one are dropped. |
| `Replaces` | | Game sound events this sound plays instead of (see below). |
| `ReplacesFor` | | Only replace the events when they start at one of these entities. |
| `PlayAt` | | Play at a later moment of the replaced events instead of their start (see below). |
| `KeepOriginal` | `false` | Leaves the replaced events audible, so the sound plays on top of them instead of in their place. |

Bus aliases:

| Alias | FMOD bus | Use |
|---|---|---|
| `world` | `bus:/dieg/w_obj/obj` | Objects in the world (the default). |
| `world_loud` | `bus:/dieg/w_obj/obj_loud` | Loud world objects. |
| `player` | `bus:/dieg/w_obj/player` | Sounds Henry makes. |
| `voice` | `bus:/dieg/dialog` | Speech. |
| `barks` | `bus:/dieg/w_obj/barks` | Shouts and short calls. |
| `ambience` | `bus:/dieg/w_beds` | Ambient beds. |
| `world_music` | `bus:/dieg/w_obj/music` | Music played in the world, such as a bard. |
| `music` | `bus:/music` | The soundtrack, under the music slider. |

The `dieg` buses pause with the game and sit under the Sound volume slider.

### Playing the game's own sounds

`Events` plays the game's sound events as the sound's variants, so a pack can reuse any game sound, pitched or louder, without shipping audio. A sound can mix files and events, and each play picks one of them. Volume, pitch, their variations, `Space`, `MaxInstances` and `Cooldown` apply to events as to files. An event keeps its own bus, distances and looping, so `Bus`, `MinDistance`, `MaxDistance`, `Loop` and `Stream` affect only files:

```ini
[my_mod_tick]
Events = event:/ui/skiptime/ui_skiptime_turn   ; the clock tick of skipping time
Space = 2d
Pitch = 0.85                                   ; lower
Volume = 4
```

Find event paths with the `EventLog` debug option below. The framework loads each event's audio when it reads the pack, so the first play starts at once. The log warns about a path that none of the game's loaded banks holds.

### Replacing the game's sounds

`Replaces` takes one or more game event paths. Each time the game starts one of those events, it is muted and your sound plays at its position instead, following it while it lasts:

```ini
[my_mod_dog]
Files = woof_1.ogg, woof_2.ogg
Replaces = event:/animals/dog/dog_bark
ReplacesFor = tvez_vorech               ; optional: only this one dog
```

To find event paths, set `EventLog` under `[Debug]` in `KCD2_SoundFramework.ini` to part of a path (`dog`) or `*` for everything. The log then lists every matching event as it starts, with its world position, and each parameter the game sets on it whenever the value changes.

`ReplacesFor` takes entity names from the game's entity system, such as `tvez_vorech`. A Lua console or mod reads an entity's name with `entity:GetName()`. An event is replaced when it starts within 2 metres of one of the named entities.

Some events run through stages: a bow shot starts with the draw and plays its release later, when the game sets one of the event's parameters. `PlayAt = <parameter>:<value>` plays your sound the first time the game sets that parameter on the event to the value or more, and `PlayAt = <parameter>` the first time it sets it at all. The event is still muted from its start:

```ini
[my_mod_bow]
Files = twang.ogg
Replaces = event:/combat/weapons/bow/bow_shot
PlayAt = arrow_release:1                ; the moment the arrow leaves the bow
```

The game also sets parameters it shares across all events, such as `daytime`; in the `EventLog` lines, use the one that changes at the moment you want.

### Changing the volume of the game's sounds

A section with `Adjusts` plays nothing of its own. It changes how loud game events play, wherever the game starts them:

```ini
[my_mod_quiet_smithing]
Adjusts = event:/foleys/professions/blacksmith/*, event:/world/objects/fire/fire_particle_bl_forge
Volume = 0.4
```

| Key | Default | Meaning |
|---|---|---|
| `Adjusts` | required | Comma-separated game event paths. `*` matches any run of characters, so `event:/foleys/professions/blacksmith/*` covers every smithing event. |
| `Volume` | `1` | 0 to 4: `0` silences the events, `0.5` halves them, above `1` makes them louder (and can clip). |

The volume is set each time the game starts an event, so a saved change applies from the next start. A sound that keeps playing, such as a grindstone's grinding or a forge fire, keeps its volume until it stops and starts again.

Find the paths with `EventLog` as above: an adjusted event's line ends with the volume it plays at. When two sections name the same event, the one loaded later wins it. An event that a sound also `Replaces` stays muted; with `KeepOriginal` it plays at the adjusted volume under your sound. The player's `[Volume]` settings for voices multiply with an adjustment of a voice event.

## Voice lines

A section with a `Voice` key is a voice line. NPCs speak it through the game's own speech system, so it plays on the dialog bus with the NPC's voice settings, and the framework adds the text, lip movement and mood.

```ini
[my_mod_guard_hello]
Voice = Localization/dialog/my_mod/mymd_hello_01, Localization/dialog/my_mod/mymd_hello_02
TextKey = mymd_hello_01, mymd_hello_02
Speaker = soul_ui_name_guard
Display = subtitle
Cooldown = 30
Mood = angry
MoodStrength = 0.8
```

| Key | Default | Meaning |
|---|---|---|
| `Voice` | required | Comma-separated takes: paths of recordings in your localization pak, without the extension. Each say picks one, never the same twice in a row. |
| `TextKey` | | Text table keys: one shared by every take, or one per take. |
| `Speaker` | | Text key of the name shown above the bottom subtitle, such as the game's `soul_ui_name_guard`, or your own key. |
| `Display` | `bubble` with text, `none` without | Where the text shows: `subtitle` (bottom, dialog style), `bubble` (above the speaker's head), `both` or `none`. |
| `Cooldown` | `0` | Seconds; says requested sooner after the last one are dropped. |
| `Mood` | | A mood the speaker's face holds while speaking (see Moods). |
| `MoodStrength` | `1` | 0 to 2; scales every weight of the mood. Below 1 tones it down, above 1 exaggerates it, up to the mood's `MaxStrength`. |
| `MoodPoses` | | Extra pose weights, or ones that override the mood's. Without `Mood`, a mood of the line's own. |
| `ReplacesVoice` | | Game voice lines this line plays instead of (see below). |
| `CutsceneActors` | | Entity names whose mouths move when your cutscene plays one of this line's recordings (see Lip movement in your cutscenes). |

### Recordings and text

The game reads voice recordings only from localization paks. Put them in your mod's `Localization/english/` folder before packing, for example `Localization/english/dialog/my_mod/mymd_hello_01.ogg`, and refer to them as `Localization/dialog/my_mod/mymd_hello_01` (no language, no extension). Ogg Vorbis is the format the game uses. Record at 16 kHz or more, or advanced lip sync falls back to the basic mouth.

Text goes in a table in `Localization/English_xml/`, in a file named after your mod (such as `text__my_mod.xml`). The game merges every table file it finds:

```xml
<Table>
<Row><Cell>mymd_hello_01</Cell><Cell>Halt, traveler.</Cell><Cell>Halt, traveler.</Cell></Row>
<Row><Cell>mymd_speaker_watchman</Cell><Cell>Watchman</Cell><Cell>Watchman</Cell></Row>
</Table>
```

Each row is the key, the source text and the translated text. Add the same files for other languages (`Localization/german/`, `Localization/German_xml/`) to translate a pack.

### Saying a line

`sfw_say <entity name> <line name>` makes an NPC say a line from the console. The entity name is the NPC's name in the game's entity system, such as `kmis_man_22` (`entity:GetName()` in Lua).

`sfw_say <entity name> <voice path> [speaker:<name key>] [bubble:<text key>] [mood:<mood>] [strength:<0..2>] [subtitle text]` speaks a single recording without a pack line, for trying things out. Henry is `Dude`:

```
sfw_say Dude Localization/dialog/open_world/lazne_a_lazebnice/aals_obje_lazebnice_ale_ty_uz__wAcW mood:surprised You're already undressed?
```

`sfw_say_at <entity name> <voice path> [mouth:off]` plays a game voice on a named entity, even one with no actor or face. Use the full `Localization/dialog/...` path with or without `.ogg`. The sound follows the entity. The game sets its range.

For lip sync on an `AnimChar` stand-in, run a compatible animation. An idle works. Use `mouth:off` to skip lip sync for that line.

Space out calls on the same entity. Voices can overlap, and only the latest lip sync controls the mouth. `sfw_stop` and `sfw_stop_all` stop pack sounds only.

### Replacing the game's voice lines

`ReplacesVoice` takes game line keys. Each time an NPC is about to say one of those lines, your line plays instead, with your recording, text and mood:

```ini
[my_mod_guard_arrest]
Voice = Localization/dialog/my_mod/mymd_arrest_01
TextKey = mymd_arrest_01
Speaker = soul_ui_name_guard
Display = subtitle
ReplacesVoice = stra_strazny_z_se_zlodeje_xNNL, stra_strazny_z_prisel_cas_ySQ2
ReplacesVoice = zaty_strazny_z_*
```

- Keys are case-insensitive. `*` matches any run of characters, so `zaty_strazny_z_*` covers every line whose key starts that way.
- An exact key always wins over a pattern, and a longer pattern wins over a shorter one, so you can catch a whole group with a pattern and give a few lines their own replacement.
- A line may repeat `ReplacesVoice` to keep long lists readable.

To find line keys, set `SpeakLog` under `[Debug]` in `KCD2_SoundFramework.ini` to part of a key or path, or `*` for everything. The log then shows every line the game speaks, with its key and its recording. The game's dialog files (`Scripts.pak`, `Quests/`) list the keys of whole conversations.

## Moods

A mood is a set of face pose weights that the speaker holds while a line plays:

```ini
[my_mod_furious]
Poses = L_browsLowerer:0.9, R_browsLowerer:0.9, L_noseWrinkler:0.5, R_noseWrinkler:0.5
```

Pose names are the face rig's poses without the `FA_POSE_` prefix: `C_` for the centre of the face, `L_` and `R_` for each side, for example `L_browsLowerer`, `R_cheekRaiser`, `C_chinRaise`. Weights run from 0 to 2; the game's own facial animation goes up to about 1.6. An optional `MaxStrength = 0..2` caps how far any line scales the mood: the defaults set it to 1 for `happy`, `smug` and `crying`, and to 1.5 for `sad` and `disgusted`, where the face pulls out of shape beyond that. `KCD2_SoundFramework_moods.ini` beside the framework lists the default moods (`angry`, `happy`, `crying`, `sad`, `scared`, `surprised`, `disgusted`, `smug`, `pain`, `worried`, `tired`) with every pose they use.

Any pack can use a mood defined in any other pack. Define a mood again under the same name in your pack to change it; packs load after the defaults, so yours wins.

On game lines that have Warhorse's own lip-sync animation, a mood moves only the upper face (brows, eyes, cheeks, nose) and the mouth stays Warhorse's. On your own lines the mood moves the whole face, with the lip movement on top.

Tune moods live: `sfw_mood_override <mood> pose:weight ...` changes a mood until the next reload (`sfw_mood_override <mood>` with no poses resets it), and `sfw_mood_dump <mood>` writes its current poses to the log, ready to paste into a pack.

## Lip movement

Your voice lines move the speaker's mouth automatically; there is nothing to set up. Players choose how under `[LipSync]` in `KCD2_SoundFramework.ini`:

- `ADVANCED`: a small model that learned from the game's own voice lines and facial animation moves the whole lower face.
- `BASIC`: jaw and lip shapes follow the loudness and spectrum of the voice.

`OffsetMs` (or `sfw_lipsync_offset <ms>` in the console) moves the mouth earlier or later than the sound.

Your recordings that the game's own dialogue and quests speak, without a pack, move the mouth too: any line the game has no lip-sync animation for gets it from the voice, in every language.

### Lip movement in your cutscenes

A cutscene plays its voice lines from a Voice track in its sequence, not through an NPC, so the game knows no speaker for them. Name the actors yourself with `CutsceneActors`: whenever a cutscene plays one of the line's recordings, those entities' mouths follow it, in every language.

```ini
[my_mod_scene_greeting]
Voice = Localization/dialog/my_mod/mymd_scene_hello_01
CutsceneActors = my_mod_scene_henry
```

The Voice key in the sequence refers to the same recording, `Localization/dialog/my_mod/mymd_scene_hello_01.ogg`. The actors are entity names, such as the doubles your scene spawns. Name only your own recordings: the game's cutscene lines keep the game's mouths.

Without a pack line, `sfw_cutscene_actors <voice> <entity> [entity ...]` names the actors for the rest of the session, ahead of any `CutsceneActors`. The voice is the recording's path or file name. With no entities, the framework forgets the voice. The Animation Framework's cutscenes send it from their `speakers` field (see its [cutscene guide](../../AnimationFramework/docs/CUTSCENES.md#playing-a-scene)).

## Console commands

| Command | What it does |
|---|---|
| `sfw_play <sound> [x y z]` | Plays a sound at a world position, or at the camera without one. |
| `sfw_stop <sound>` | Stops all copies of a pack sound. |
| `sfw_stop_all` | Stops all pack sounds. |
| `sfw_say <entity> <line or voice path> ...` | An NPC says a voice line (see Saying a line). |
| `sfw_say_at <entity> <voice path> [mouth:off]` | Plays a game voice that follows a named entity. |
| `sfw_cutscene_actors <voice> [entity ...]` | Names the actors whose mouths follow a recording in a cutscene, for the session. No entities forgets it (see Lip movement in your cutscenes). |
| `sfw_mood_override <mood> [pose:weight ...]` | Changes a mood until the next reload. |
| `sfw_mood_dump <mood>` | Writes a mood's poses to the log. |
| `sfw_lipsync_offset <ms>` | Moves the mouth earlier (positive) or later (negative). |
| `sfw_reload` | Stops every framework sound and reads every pack again. Use it after adding a new pack file. |
| `sfw_list` | Writes every sound, voice line and mood to the log. |
| `sfw_lines_find <first> <count>` | Searches the game's voice lines (see below). |
| `sfw_lines_line <voice path>` | Gets one voice file's line. |

### Checking the version from Lua

The ASI and KCSE builds publish their version as `major.minor.patch` when they register the console commands.

```lua
local version = System.GetCVar("sfw_version") or ""
local hasSoundFramework = version ~= ""
```

Use your fallback for a missing or empty value. Older builds may lack this variable. The framework clears it when it removes its commands. Compare version numbers one component at a time. A version check cannot guarantee that a specific command works.

### Listing the game's voice lines from a script

A picker needs no list of its own: the framework reads every voice file of the game, its text in the game's language and who says it from the game's files. The first request in a session starts that on a background thread, which takes a few seconds. Later sessions load `KCD2_SoundFramework_lines.cache` beside the framework, which rebuilds when the game's files or languages change. Game Lua cannot call the framework, so a search goes over a console variable, and the answer is there on the next line of the script:

```lua
System.SetCVar("sfw_lines_text", "greetings")      -- found in who says it or the text, any case; empty finds all
System.ExecuteCommand("sfw_lines_find 0 20")       -- first match (from 0), how many, up to 200
local answer = System.GetCVar("sfw_lines_text")    -- how many match in all, then a line each
```

The first line of the answer is the word `building` until the list is ready, so ask again in a moment, or `failed`, with the reason in `KCD2_SoundFramework.log`. A line holds tab-separated fields: the voice path to give `sfw_say` or `wh_snd_playfile` after `Localization/dialog/`, who says it (`Role (Actor)` as far as it is known, maybe empty), and the text. Henry's lines come first, shortest first.

## How voice lines share a speaker

A character says one line at a time, and the game respects that for your lines as it does for its own:

- **Your line waits for the character's line.** A pack line asked for while the character is speaking starts when that line ends, so the game's own line and its subtitle finish normally. A line still waiting after 10 seconds is dropped.
- **The game waits for your line.** Greetings, barks and conversation lines for a character who is speaking one of your lines start only after it ends. A minute-long line on a character the player is about to talk to delays the conversation by that minute, so keep long lines for characters the player does not talk to, or keep them short.
- **The face follows the sound.** The mouth, the mood and the subtitle start when the line's sound actually starts and stop when it ends, also when the game cuts it short (for example when the character dies or a conversation ends). They pause with the game in the pause menu and the inventory.
- **Length:** the game stops any line 100 seconds after its sound starts, so keep each recording under 100 seconds.
- **Loading a save** stops every pack line and pack sound that is still playing.

## Reloading

- **Pack INIs:** saving one reloads every pack within a second. A new pack file is picked up by `sfw_reload`.
- **Loose sound files:** changes are picked up on the next reload.
- **Recordings and text in paks:** the game reads its paks only at startup, so these need a restart.
