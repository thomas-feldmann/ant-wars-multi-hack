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
| **Aimbot**<br>Turns the view to the enemy closest to the crosshair, inside the circle.<br><br>Looks for enemies whose head (or body) lies inside the aim field around your crosshair and turns your view onto the best one. It keeps its current target unless another enemy is clearly better, so it does not flick back and forth between two enemies. Hidden enemies are ignored unless “Aim through walls” is on.<br><br>*Setting:* on or off, off by default<br>*Detected:* yes, when the aim jumps to enemies or sticks to them too evenly. Strong smoothing makes it harder. | <img src="screenshots/03_aimbot.webp" width="420" alt="Aimbot"> |
| **Activation**<br>The aimbot works while you fire, while you hold Alt, or always.<br><br>Decides when the aimbot may turn your view. “While firing” aims only while you hold the attack key. “Alt key” aims while you hold the left Alt key, so you can aim first and shoot later. “Always” aims whenever an enemy is in the field. With auto fire on, the aimbot works without any key.<br><br>*Setting:* while firing, Alt key or always; default while firing<br>*Detected:* as part of the aimbot. | <img src="screenshots/05_aim_key.webp" width="420" alt="Activation"> |
| **Smoothing**<br>Turns more slowly, so it looks more like a hand (1 to 30).<br><br>At 1 the view snaps onto the target at once. Higher values close only part of the gap in each frame, so the view glides onto the enemy; at 30 it takes more than a second to settle. Slow turning looks less like a machine, but it still follows enemies more evenly than a hand.<br><br>*Setting:* 1 to 30, default 1<br>*Detected:* the stronger the smoothing, the harder for the server. | <img src="screenshots/06_aim_smooth.webp" width="420" alt="Smoothing"> |
| **Field**<br>How far from the crosshair an enemy may be, from 2 to 180 degrees. The circle shows it.<br><br>Only enemies within this cone around your crosshair are considered. The value is the full width: 30 degrees means 15 degrees in every direction, 180 reaches everything in front of you up to the sides. The orange circle (“Show aim field”, on by default) shows the field on the screen; above 150 degrees it is no longer drawn.<br><br>*Setting:* 2 to 180 degrees in steps of 2, default 30<br>*Detected:* a wide field lets the aim jump further, which is easier to detect. | <img src="screenshots/20_fovcircle.webp" width="420" alt="Field"> |
| **Head or body**<br>Aims at the head or at the body. Here: body, with the fixed crosshair.<br><br>“Head” aims at the head hit zone, so hits count as headshots. “Body” aims at the middle of the body: a bigger target, but without the headshot bonus.<br><br>*Setting:* head or body, default head<br>*Detected:* as part of the aimbot. | <img src="screenshots/04_aim_body.webp" width="420" alt="Head or body"> |
| **Aim through walls**<br>Also aims at enemies behind cover. Shots still hit the wall.<br><br>Normally the aimbot only takes enemies with a free line of sight. With this on, it also picks and follows enemies behind cover. Your shots still hit the wall, but you already aim at the right spot when the enemy steps out. The official servers send hidden enemies only shortly before they can come into sight, so there it works only at close range.<br><br>*Setting:* on or off, off by default<br>*Detected:* yes, when the aim follows a hidden enemy. | <img src="screenshots/07_aim_walls.webp" width="420" alt="Aim through walls"> |
| **Silent aim**<br>Your view stays where it is, but the shot goes to the enemy. The dial shows what the server sees.<br><br>The aimbot no longer turns your own view. Instead, the view direction sent to the server is replaced by the direction to the target, and your shots and abilities wait until the server has that view (about 50 milliseconds, at most 0.3 seconds). On your screen you aim past the enemy and still hit. A diamond marks the target, and the dial at the bottom shows your own view in white and the one the server sees in orange. Needs the aimbot.<br><br>*Setting:* on or off, off by default<br>*Detected:* yes, when the view jumps to an enemy only for the shot. Small jumps stay below the limit. | <img src="screenshots/30_silent.webp" width="420" alt="Silent aim"> |
| **Human aim**<br>Aims like a hand: late, in a curve, with overshoot and tremor.<br><br>Instead of turning straight onto the target, the aim moves like a hand on a mouse: it starts 0.16 to 0.3 seconds late, follows where the enemy was a moment ago, turns in a slight curve, overshoots and trembles a little. With auto fire it accepts a slightly larger miss before firing. The “quiet” profile uses it.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. It follows enemies with the delay and the tremor of a hand. | <img src="screenshots/31_human.webp" width="420" alt="Human aim"> |
| **Lead**<br>With rockets and spears it aims at the place where the enemy will be.<br><br>Rockets, spears and homing stings need time to fly. For these weapons the aimbot aims at the point where the enemy will be when the shot arrives, worked out from the enemy’s speed, the flight time and your ping. For weapons that hit at once it changes nothing. With “Flight paths” a green square shows that point.<br><br>*Setting:* on or off, on by default<br>*Detected:* as part of the aimbot. | <img src="screenshots/32_lead.webp" width="420" alt="Lead"> |
| **Choice of enemy**<br>Closest to the crosshair, weakest, nearest, or healers first.<br><br>Which enemy the aimbot takes when several are in the field. “At the crosshair” takes the one closest to your crosshair. “Weakest” takes the one with the least health, “nearest” the one closest to you. “Healers first” prefers support classes and otherwise takes the one at the crosshair.<br><br>*Setting:* at the crosshair, weakest, nearest or healers first; default at the crosshair<br>*Detected:* as part of the aimbot. | <img src="screenshots/33_priority.webp" width="420" alt="Choice of enemy"> |
| **Auto fire**<br>Fires by itself as soon as the aimbot has an enemy.<br><br>Holds the attack key for you as soon as the aimbot has a visible target and the aim is on it (within 1.5 degrees, 2.5 with human aim), and lets go when it is not. Needs the aimbot; with auto fire on, the aimbot works without pressing a key.<br><br>*Setting:* on or off, off by default<br>*Detected:* through the aimbot it needs. | <img src="screenshots/08_autofire.webp" width="420" alt="Auto fire"> |
| **Trigger bot**<br>You aim, and it fires when the crosshair touches an enemy.<br><br>Works without the aimbot: you aim yourself, and the trigger bot fires as soon as the line through your crosshair passes through a visible enemy’s body, and stops when it leaves. Together with your own aim it feels like perfect reflexes.<br><br>*Setting:* on or off, off by default<br>*Detected:* yes, when shots come faster than anybody can react. A long delay makes it harder. | <img src="screenshots/09_trigger.webp" width="420" alt="Trigger bot"> |
| **Trigger delay**<br>Waits up to 300 ms before firing.<br><br>How long the trigger bot waits after the crosshair touches an enemy before it fires. A delay looks more like a human reaction and is harder to detect, but the enemy may leave the crosshair meanwhile.<br><br>*Setting:* 0 to 300 ms in steps of 10, default 0<br>*Detected:* the longer the delay, the harder for the server. | <img src="screenshots/10_trigger_delay.webp" width="420" alt="Trigger delay"> |

### Visuals

| Function | Picture |
|---|---|
| **Boxes**<br>Frames around all enemies, also behind walls: green is visible, red is hidden.<br><br>Draws a frame around every enemy in front of you, at any distance and through walls. Green means a free line of sight, red means hidden. The frame follows the size of the body on the screen, so it also hints at the distance.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. On the official servers hidden enemies only appear shortly before they come into sight. | <img src="screenshots/11_boxes.webp" width="420" alt="Boxes"> |
| **Glowing enemies**<br>Enemies glow, also through walls: green is visible, red is hidden.<br><br>Covers the models of all enemies with a glow that shines through walls, green when visible and red when hidden. Unlike frames it shows the whole shape and which way an enemy is facing.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/34_glow.webp" width="420" alt="Glowing enemies"> |
| **Name and class**<br>Name of each enemy, also through walls.<br><br>Above every enemy: player name and class, also through walls. So you know whether a tank, a healer or a sniper is coming before you see them.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/12_names.webp" width="420" alt="Name and class"> |
| **Health**<br>Health bar beside each enemy.<br><br>A narrow bar on the left of each enemy’s frame shows the health left. It shrinks and turns from green to red, so you can pick the weakest target.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/13_health.webp" width="420" alt="Health"> |
| **Distance**<br>Distance to each enemy in metres.<br><br>Below each enemy: the distance in metres and the exact health points, for example “23 m · 180”.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/14_distance.webp" width="420" alt="Distance"> |
| **Lines to enemies**<br>Lines from the bottom of the screen to every enemy.<br><br>A line from the bottom middle of the screen to the feet of every enemy in front of you, green when visible and red when hidden. It helps to notice enemies at the edge of the screen.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/15_lines.webp" width="420" alt="Lines to enemies"> |
| **Trails**<br>Shows where each enemy walked in the last four seconds.<br><br>Records where every enemy is ten times a second and draws the path of the last four seconds as an orange line that fades out. You see where an enemy came from and where it is heading.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/35_trails.webp" width="420" alt="Trails"> |
| **Flight paths**<br>Shows where rockets, spears and thrown capsules are going to hit, and when.<br><br>Shows flying resin rockets, spears and homing flies as a red line up to where they will hit, with a circle at the point of impact and the seconds until then. Thrown capsules such as the flash capsule get their whole arc in orange with the time until they burst. With your own slow weapon, a green square shows where to aim at a moving enemy.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/36_paths.webp" width="420" alt="Flight paths"> |
| **Cooldowns and disguise**<br>Shows enemy cooldowns and ultimate charge, and reveals cloaked enemies.<br><br>Below each enemy: the ultimate charge in percent, the seconds left until the second ability and the movement ability are ready, and the words DISGUISED or CLOAKED when an enemy is disguised as one of your team or invisible. Cloaked enemies keep their frame, so cloaking no longer hides them.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/16_skills.webp" width="420" alt="Cooldowns and disguise"> |
| **Radar**<br>Second radar with all enemies.<br><br>A second, square radar on the left edge with every enemy as a red dot, also those behind walls. It turns with your view, so up is always forward, and reaches about 60 metres in each direction; enemies further away sit at the edge.<br><br>*Setting:* on or off, on by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/17_radar.webp" width="420" alt="Radar"> |
| **Spectator list**<br>Names of everybody who is only watching the match.<br><br>Lists everybody who is only watching the match, with their number, so you see whether someone could be watching you. A server without a screen does not count.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/37_spectators.webp" width="420" alt="Spectator list"> |
| **No flash**<br>Removes blinding effects. Without it the screen is white.<br><br>Flash capsules and other blinding effects no longer blind you: the screen stays clear when one bursts in front of you. Without this function it turns white for a moment.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/19_noflash.webp" width="420" alt="No flash"> |
| **Fixed crosshair**<br>Additional crosshair that never changes.<br><br>A small green cross exactly in the middle of the screen that never spreads or changes with the weapon.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/21_crosshair.webp" width="420" alt="Fixed crosshair"> |
| **Field of view**<br>From 60 to 140 degrees. Here: 140.<br><br>Widens the view so you see more to the sides. 0 keeps the game’s own field of view. It switches off while you look through a scope or binoculars.<br><br>*Setting:* 60 to 140 degrees in steps of 10, or 0 for the game’s value; default 0<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/23_fov_140.webp" width="420" alt="Field of view"> |
| **Own speed**<br>Shows your speed in metres per second.<br><br>Shows your current speed on the ground in metres per second in the middle of the screen, including the speed hack. Handy to set the speed hack: the class in the picture runs 3.9 m/s.<br><br>*Setting:* on or off, off by default<br>*Detected:* no, the server cannot see your screen. | <img src="screenshots/26_speed_normal.webp" width="420" alt="Own speed"> |

### Movement

| Function | Picture |
|---|---|
| **Bunny hop**<br>Hold jump to jump again at every landing.<br><br>Hold the jump key and you jump again the moment you land, without timing it yourself. Only for walking classes; flying ones are not affected.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. | <img src="screenshots/24_bhop.webp" width="420" alt="Bunny hop"> |
| **Auto strafe**<br>Presses the matching side key in the air when you turn.<br><br>While you are in the air and turn the mouse, it presses sideways in the direction of the turn, like the air strafing of older shooters. Only for walking classes.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. | <img src="screenshots/25_strafe.webp" width="420" alt="Auto strafe"> |
| **Speed hack**<br>Runs at up to 300 percent. Here: 200 percent, 7.8 instead of 3.9 m/s.<br><br>Runs your ant’s clock faster on your own computer. It moves faster, and your game tells the server that more time has passed than really has.<br><br>*Setting:* 100 (normal) to 300 percent in steps of 10, default 100<br>*Detected:* yes, the client reports more movement time than has passed. | <img src="screenshots/27_speed_200.webp" width="420" alt="Speed hack"> |
| **Anti-aim**<br>Your body spins or twitches for everybody else. The own picture stays calm, and for a shot the view is right again.<br><br>Changes only the view direction your computer sends to the server. “Spin” turns your body round and round with the head pointing down, “jitter” throws it 110 degrees to the left and right in turn. Other players see a spinning or twitching ant whose head is hard to hit. Your own picture stays calm, and for every shot or ability the real view is sent first, so you still hit.<br><br>*Setting:* off, spin or jitter; default off<br>*Detected:* yes, nobody turns that much for seconds. | <img src="screenshots/38_antiaim.webp" width="420" alt="Anti-aim"> |
| **Fake lag**<br>Holds back your movement for up to 400 ms and sends it at once, so you move in jerks.<br><br>Holds back your movement packets for up to the set time and then sends them all at once. Other players see you stand still and then jump ahead, which makes you hard to hit. A bar shows how many packets are being held. Only in network matches.<br><br>*Setting:* 0 to 400 ms in steps of 20, default 0<br>*Detected:* yes, from about 120 ms, because the bursts are too regular for a bad connection. | <img src="screenshots/39_fakelag.webp" width="420" alt="Fake lag"> |

### Abilities

| Function | Picture |
|---|---|
| **Dodge when hit**<br>Uses the movement ability at the moment you are hit.<br><br>As soon as you lose more than 2 percent of your health at once, it fires your movement ability (dash, leap, roll and so on) if it is ready. Classes whose movement ability is a held sprint are left out.<br><br>*Setting:* on or off, off by default<br>*Detected:* yes, when the answer to a hit comes faster than anybody can react. | <img src="screenshots/40_dodge.webp" width="420" alt="Dodge when hit"> |
| **Heal when low**<br>Uses healing, armour or shield below 60 percent health.<br><br>Below 60 percent health it uses your second ability or your utility ability if one of them heals or gives armour or a shield, at most twice a second. Classes without such an ability get nothing from it.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. | <img src="screenshots/41_heal.webp" width="420" alt="Heal when low"> |
| **Ultimate on sight**<br>Fires a charged ultimate as soon as an enemy is in front of you.<br><br>When your ultimate is fully charged and the mode allows ultimates, it fires as soon as a visible enemy is within 15 metres and no more than 35 degrees from your view.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. | <img src="screenshots/42_ultimate.webp" width="420" alt="Ultimate on sight"> |
| **Melee up close**<br>Strikes as soon as an enemy is close enough.<br><br>Uses the quick melee attack whenever a visible enemy is within 1.5 metres in front of you, about once a second.<br><br>*Setting:* on or off, off by default<br>*Detected:* no. | <img src="screenshots/43_melee.webp" width="420" alt="Melee up close"> |

### Menu

| Function | Picture |
|---|---|
| **Profiles**<br>Your own settings, "quiet" or "everything", switched with one key.<br><br>The first row of the menu switches between three sets. “Own” are your own settings. “Quiet” is close to a good player: human aim in a narrow 14 degree field with lead, frames, names, health, distance, cooldowns, radar, trails and the spectator list. “Everything” turns on almost all functions: silent aim always active on the weakest enemy in 180 degrees, auto fire, all displays, bunny hop, auto strafe, 150 percent speed, spinning anti-aim, 160 ms fake lag and all automatic abilities. Changing any value by hand switches back to “own”; your own values are kept while you try a profile.<br><br>*Setting:* own, quiet or everything; default own<br>*Detected:* depends on the functions in the profile. | <img src="screenshots/44_profiles.webp" width="420" alt="Profiles"> |
| **Keys**<br>Press 0 to 9 on the number pad in the menu to put a function on that key. Settings are saved.<br><br>In the menu, select a function and press 0 to 9 on the number pad to put it on that key; the same digit again removes it. In the game the key then switches the function on or off, moves to the next choice, or jumps between the normal and the last value. Settings and keys are saved in MultiHack.txt in the game’s Saved folder and loaded at the next start. Delete turns all functions off at once, and on again.<br><br>*Setting:* number pad 0 to 9 per function | <img src="screenshots/45_keys.webp" width="420" alt="Keys"> |

## Download

The Multi-Hack is available only on the [Ant Wars homepage](https://ant-wars.org/multi-hack.html?ref=github), not on GitHub: Linux ZIP and AppImage, about 1.5 GB each, with SHA-256 checksums. Linux x86-64 with Vulkan; there is no Windows or macOS build yet.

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
