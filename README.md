# Ant Wars Multi-Hack

An official test cheat for my own game [Ant Wars](https://ant-wars.org/?ref=github): aimbot, trigger bot, player overlay and movement cheats in the style of the multi-hacks for older shooters. The cheats and the protection against them are our own, without third-party anti-cheat software. The Multi-Hack is the opponent our cheat detection has to beat.

![The menu in the game](screenshots/01_menu.webp)

## It does not work on normal servers

- The Multi-Hack is a separate edition of the game with its own network version. Normal Ant Wars servers refuse the connection, and normal players cannot join its servers.
- It works in single player, in matches you host with this edition, and on servers of this edition.
- The server has the last word: with `-awnocheats`, all functions stay off for everybody.
- There is no protection bypass in it and nothing that hides it. A permanent label on the screen shows that it is running.

## Cheat detection

Servers of this edition watch for cheats. Nobody is banned. Instead, a red message appears:

![Red message after a detection](screenshots/notice_aim_lock.webp)

The server judges only what it sees itself: the reported movement time, the view direction and the moment of firing. The Multi-Hack does not report itself.

| Cheat | Detected? |
|---|---|
| Speed hack | Yes, the client reports more movement time than has passed |
| Aimbot | Yes, if the aim jumps to enemies or sticks to them too evenly. Strong smoothing makes it harder |
| Aiming through walls | Yes, if the aim follows a hidden enemy |
| Trigger bot | Yes, if shots come faster than anybody can react. A long delay makes it harder |
| Boxes, names, radar and other displays | No. The server cannot see what your screen shows |
| Bunny hop, field of view, no flash | No |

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
| **Auto fire**<br>Fires by itself as soon as the aimbot has an enemy. | <img src="screenshots/08_autofire.webp" width="420" alt="Auto fire"> |
| **Trigger bot**<br>You aim, and it fires when the crosshair touches an enemy. | <img src="screenshots/09_trigger.webp" width="420" alt="Trigger bot"> |
| **Trigger delay**<br>Waits up to 300 ms before firing. | <img src="screenshots/10_trigger_delay.webp" width="420" alt="Trigger delay"> |

### Visuals

| Function | Picture |
|---|---|
| **Boxes**<br>Frames around all enemies, also behind walls: green is visible, red is hidden. | <img src="screenshots/11_boxes.webp" width="420" alt="Boxes"> |
| **Name and class**<br>Name of each enemy, also through walls. | <img src="screenshots/12_names.webp" width="420" alt="Name and class"> |
| **Health**<br>Health bar beside each enemy. | <img src="screenshots/13_health.webp" width="420" alt="Health"> |
| **Distance**<br>Distance to each enemy in metres. | <img src="screenshots/14_distance.webp" width="420" alt="Distance"> |
| **Lines to enemies**<br>Lines from the bottom of the screen to every enemy. | <img src="screenshots/15_lines.webp" width="420" alt="Lines to enemies"> |
| **Cooldowns and disguise**<br>Shows enemy cooldowns and ultimate charge, and reveals cloaked enemies. | <img src="screenshots/16_skills.webp" width="420" alt="Cooldowns and disguise"> |
| **Radar**<br>Second radar with all enemies. | <img src="screenshots/17_radar.webp" width="420" alt="Radar"> |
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

## Download

- [Linux ZIP](https://ant-wars.org/downloads/editions/2026-12-20/Ant-Wars-Multi-Hack-Linux.zip) (1483 MiB)
- [Linux AppImage](https://ant-wars.org/downloads/editions/2026-12-20/Ant-Wars-Multi-Hack-Linux-x86_64.AppImage) (1466 MiB)
- [SHA-256 checksums](https://ant-wars.org/downloads/editions/2026-12-20/SHA256SUMS.txt)

The files are also attached to the [release](https://github.com/thomas-feldmann/ant-wars-multi-hack/releases/latest). Linux x86-64 with Vulkan; there is no Windows or macOS build yet.

Linux: unpack the ZIP and start `AntWars.sh`, or make the AppImage executable and start it.

**Own test server:** the same download is also the server.

```sh
./AntWars.sh -awheadlesshost -nullrhi -nosound -unattended -port=7777
```

Others join with this edition and `-awjoin=ADDRESS:7777`. `aw.CheatDetection 0` in the server console turns the detection off.

## Source

[`source`](source) contains the code of the Multi-Hack itself. The game and the detection are not open source, so you cannot build it from this repository alone.

The code in `source` is under the [MIT License](LICENSE). The game, its name and the screenshots are not. The code was written with Claude Code.

Please do not use it as a template for cheats in other games.
