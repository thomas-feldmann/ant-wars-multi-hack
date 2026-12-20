# Ant Wars Multi-Hack

An official test cheat for my own game [Ant Wars](https://ant-wars.org/?ref=github): aimbot, silent aim, trigger bot, player overlay, movement cheats and automatic abilities in the style of the multi-hacks for older shooters. The cheats and the protection against them are our own, without third-party anti-cheat software. The Multi-Hack is the opponent our cheat detection has to beat.

![The menu in the game](screenshots/01_menu.webp)

## Where it works

- On the official Ant Wars servers. Cheats are allowed there for testing, the scoreboard says so, and the server tries to catch you.
- In single player and in matches you host with this edition. Normal players can join those as well.
- On all other servers you can play, but the cheats stay off: the server has to allow them.
- There is no protection bypass in it and nothing that hides it. A permanent label on your screen shows that it is running.

## Cheat detection

The official servers watch for cheats. Nobody is banned. Instead, the player sees a red message:

![Red message after a detection](screenshots/notice_aim_lock.webp)

The server judges only what it sees itself: the movement packets, the view direction, and the moment of firing or using an ability. The Multi-Hack does not report itself.

| Cheat | Detected? |
|---|---|
| Speed hack | Yes, the client reports more movement time than has passed |
| Aimbot | Yes, if the aim jumps to enemies or sticks to them too evenly. Strong smoothing makes it harder |
| Aiming through walls | Yes, if the aim follows a hidden enemy |
| Trigger bot | Yes, if shots come faster than anybody can react. A long delay makes it harder |
| Silent aim | Yes, if the view jumps to an enemy only for the shot. Small jumps stay below the limit |
| Anti-aim | Yes, nobody turns that much for seconds |
| Fake lag | Yes, from about 120 ms, because the bursts are too regular for a bad connection |
| Automatic dodge | Yes, if the answer to a hit comes faster than anybody can react |
| Human aim | No. It follows enemies with the delay and the tremor of a hand |
| Healing, ultimate and melee by themselves | No |
| Boxes, glow, trails, names, radar and other displays | No. The server cannot see what your screen shows |
| Bunny hop, field of view, no flash | No |

The official servers also no longer send enemies that are behind walls until shortly before they can come into sight. What the own computer does not know, no cheat can show: boxes, glow and radar show hidden enemies there only when they are close or about to appear. In your own matches they still show everybody.

The limits were set with automated tests, not with many real players. False alarms are possible, which is one more reason why nobody is banned.

## Functions

Insert opens the menu, the arrow keys select and change, Delete turns everything off or on again.

### Aim

| Function | Picture |
|---|---|
| **Aimbot**<br>Turns the view to the enemy closest to the crosshair, inside the circle. | <img src="screenshots/03_aimbot.webp" width="420" alt="Aimbot"> |
| **Activation**<br>The aimbot works while you fire, while you hold Alt, or always. | <img src="screenshots/05_aim_key.webp" width="420" alt="Activation"> |
| **Smoothing**<br>Turns more slowly, so it looks more like a hand (1 to 30). | <img src="screenshots/06_aim_smooth.webp" width="420" alt="Smoothing"> |
| **Field**<br>How far from the crosshair an enemy may be, from 2 to 180 degrees. The circle shows it. | <img src="screenshots/20_fovcircle.webp" width="420" alt="Field"> |
| **Head or body**<br>Aims at the head or at the body. Here: body, with the fixed crosshair. | <img src="screenshots/04_aim_body.webp" width="420" alt="Head or body"> |
| **Aim through walls**<br>Also aims at enemies behind cover. Shots still hit the wall. | <img src="screenshots/07_aim_walls.webp" width="420" alt="Aim through walls"> |
| **Silent aim**<br>Your view stays where it is, but the shot goes to the enemy. The dial shows what the server sees. | <img src="screenshots/30_silent.webp" width="420" alt="Silent aim"> |
| **Human aim**<br>Aims like a hand: late, in a curve, with overshoot and tremor. | <img src="screenshots/31_human.webp" width="420" alt="Human aim"> |
| **Lead**<br>With rockets and spears it aims at the place where the enemy will be. | <img src="screenshots/32_lead.webp" width="420" alt="Lead"> |
| **Choice of enemy**<br>Closest to the crosshair, weakest, nearest, or healers first. | <img src="screenshots/33_priority.webp" width="420" alt="Choice of enemy"> |
| **Auto fire**<br>Fires by itself as soon as the aimbot has an enemy. | <img src="screenshots/08_autofire.webp" width="420" alt="Auto fire"> |
| **Trigger bot**<br>You aim, and it fires when the crosshair touches an enemy. | <img src="screenshots/09_trigger.webp" width="420" alt="Trigger bot"> |
| **Trigger delay**<br>Waits up to 300 ms before firing. | <img src="screenshots/10_trigger_delay.webp" width="420" alt="Trigger delay"> |

### Visuals

| Function | Picture |
|---|---|
| **Boxes**<br>Frames around all enemies, also behind walls: green is visible, red is hidden. | <img src="screenshots/11_boxes.webp" width="420" alt="Boxes"> |
| **Glowing enemies**<br>Enemies glow, also through walls: green is visible, red is hidden. | <img src="screenshots/34_glow.webp" width="420" alt="Glowing enemies"> |
| **Name and class**<br>Name of each enemy, also through walls. | <img src="screenshots/12_names.webp" width="420" alt="Name and class"> |
| **Health**<br>Health bar beside each enemy. | <img src="screenshots/13_health.webp" width="420" alt="Health"> |
| **Distance**<br>Distance to each enemy in metres. | <img src="screenshots/14_distance.webp" width="420" alt="Distance"> |
| **Lines to enemies**<br>Lines from the bottom of the screen to every enemy. | <img src="screenshots/15_lines.webp" width="420" alt="Lines to enemies"> |
| **Trails**<br>Shows where each enemy walked in the last four seconds. | <img src="screenshots/35_trails.webp" width="420" alt="Trails"> |
| **Flight paths**<br>Shows where rockets, spears and thrown capsules are going to hit, and when. | <img src="screenshots/36_paths.webp" width="420" alt="Flight paths"> |
| **Cooldowns and disguise**<br>Shows enemy cooldowns and ultimate charge, and reveals cloaked enemies. | <img src="screenshots/16_skills.webp" width="420" alt="Cooldowns and disguise"> |
| **Radar**<br>Second radar with all enemies. | <img src="screenshots/17_radar.webp" width="420" alt="Radar"> |
| **Spectator list**<br>Names of everybody who is only watching the match. | <img src="screenshots/37_spectators.webp" width="420" alt="Spectator list"> |
| **No flash**<br>Removes blinding effects. Without it the screen is white. | <img src="screenshots/19_noflash.webp" width="420" alt="No flash"> |
| **Fixed crosshair**<br>Additional crosshair that never changes. | <img src="screenshots/21_crosshair.webp" width="420" alt="Fixed crosshair"> |
| **Field of view**<br>From 60 to 140 degrees. Here: 140. | <img src="screenshots/23_fov_140.webp" width="420" alt="Field of view"> |
| **Own speed**<br>Shows your speed in metres per second. | <img src="screenshots/26_speed_normal.webp" width="420" alt="Own speed"> |

### Movement

| Function | Picture |
|---|---|
| **Bunny hop**<br>Hold jump to jump again at every landing. | <img src="screenshots/24_bhop.webp" width="420" alt="Bunny hop"> |
| **Auto strafe**<br>Presses the matching side key in the air when you turn. | <img src="screenshots/25_strafe.webp" width="420" alt="Auto strafe"> |
| **Speed hack**<br>Runs at up to 300 percent. Here: 200 percent, 7.8 instead of 3.9 m/s. | <img src="screenshots/27_speed_200.webp" width="420" alt="Speed hack"> |
| **Anti-aim**<br>Your body spins or twitches for everybody else. The own picture stays calm, and for a shot the view is right again. | <img src="screenshots/38_antiaim.webp" width="420" alt="Anti-aim"> |
| **Fake lag**<br>Holds back your movement for up to 400 ms and sends it at once, so you move in jerks. | <img src="screenshots/39_fakelag.webp" width="420" alt="Fake lag"> |

### Abilities

| Function | Picture |
|---|---|
| **Dodge when hit**<br>Uses the movement ability at the moment you are hit. | <img src="screenshots/40_dodge.webp" width="420" alt="Dodge when hit"> |
| **Heal when low**<br>Uses healing, armour or shield below 60 percent health. | <img src="screenshots/41_heal.webp" width="420" alt="Heal when low"> |
| **Ultimate on sight**<br>Fires a charged ultimate as soon as an enemy is in front of you. | <img src="screenshots/42_ultimate.webp" width="420" alt="Ultimate on sight"> |
| **Melee up close**<br>Strikes as soon as an enemy is close enough. | <img src="screenshots/43_melee.webp" width="420" alt="Melee up close"> |

### Menu

| Function | Picture |
|---|---|
| **Profiles**<br>Your own settings, "quiet" or "everything", switched with one key. | <img src="screenshots/44_profiles.webp" width="420" alt="Profiles"> |
| **Keys**<br>Press 0 to 9 on the number pad in the menu to put a function on that key. Settings are saved. | <img src="screenshots/45_keys.webp" width="420" alt="Keys"> |

## Download

- [Linux ZIP](https://ant-wars.org/downloads/editions/2026-12-20-3/Ant-Wars-Multi-Hack-Linux.zip) (1483 MiB)
- [Linux AppImage](https://ant-wars.org/downloads/editions/2026-12-20-3/Ant-Wars-Multi-Hack-Linux-x86_64.AppImage) (1466 MiB)
- [SHA-256 checksums](https://ant-wars.org/downloads/editions/2026-12-20-3/SHA256SUMS.txt)

The files are also attached to the [release](https://github.com/thomas-feldmann/ant-wars-multi-hack/releases/latest). Linux x86-64 with Vulkan; there is no Windows or macOS build yet.

Linux: unpack the ZIP and start `AntWars.sh`, or make the AppImage executable and start it.

**Own server:** the same download is also the server.

```sh
./AntWars.sh -awheadlesshost -nullrhi -nosound -unattended -port=7777
```

Others join with `-awjoin=ADDRESS:7777`. With `-awnocheats`, all cheats stay off for everybody. The detection only runs on the official servers and is not part of the download.

## Source

[`source`](source) contains the code of the Multi-Hack itself. The game and the detection are not open source, so you cannot build it from this repository alone.

The code in `source` is under the [MIT License](LICENSE). The game, its name and the screenshots are not. The code was written with Claude Code.

Please do not use it as a template for cheats in other games.
