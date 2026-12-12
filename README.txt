v0.10.0 - CHAPTER 5 "ROOFTOP RULES" (first-person 3D). Title menu > ROOFTOP RULES (3D).
L-stick move, R-stick look, A use/hold, B hurry, + pause. New files: r3d.hpp people3d.hpp hair3d.hpp rooftop.hpp.
PC build now also needs -lGLESv2.

ILOT14 WORLD  v0.6.0 M2  (Nintendo Switch homebrew, C++ / SDL2 / libnx)

CONTROLS
  Left stick / D-pad   walk (menus: move)
  A                    talk / use / confirm
  B                    back
  +                    pause menu (save, settings, quit to title)
  Y (after failing a minigame)  skip it
  X (in Save Slots)    delete a slot (press twice)

FILES
  main.cpp        game loop, menus, test bot
  engine.hpp      saves, story VM, world logic
  render.hpp      all drawing (world, scenes, blueprint menus)
  mini.hpp        minigames (roundup, timing, fight, catch, maze, roof)
  data.hpp        FLOORS, ROOMS and CHARACTERS  <- edit names / colors here
  script.hpp      script parser + validator
  story_core.hpp  doors + objects text
  story_chats_a/b idle chat with options for every character
  story_days_1..4  days 1-5, 6-12, 13-21, 22-31

WRITING STORY (inside the R"IL( ... )IL" blocks)
  script day_7          start a script (days are day_1 .. day_31)
  title Name            day title card
  say Name|Text         dialogue.   say |Text = narration.   Name@key picks a character (Adam@adam_l3)
  choose                then lines:  > Option text => label
  label x / goto x      jump around
  set flag [n] / add flag n / if flag label / ifnot flag label / ifge flag n label / ifday n label
  scene bg char1 char2  cutscene. bg: room outside sunset night backrooms roof workshop hornet shop inn elev garage void
  scene off             back to walking
  goal Text             top-left objective
  await talk KEY        wait until you talk to that character
  await door ROOMID     wait for a door (e.g. SECRET, M-002)
  await use OBJ         wait for an object
  await floor KEY       wait until you reach a floor (lethal main common unc rare special teen roof lobby
                        ulobby park1 park2 shaft ctrl vent bots inn)
  await items N         wait until you carry N items
  spawn item floor x    drop a pickup.  obj id floor x Label  = interactable.  npc key floor x = move a character
  mini roundup 5 45 | timing 5 3 Label | fight 8 5 hornets | catch 10 3 coins | maze 3 1 | roof 1
  lock floor / unlock floor   elevator access
  fx flash|shake|fadeout|fadein|black|clear     wait N   card A|B   endday
  Idle chat: script chat_KEY (or chat_KEY_d12 for a day-12 only version).

TEST ON PC (needs SDL2):
  g++ -std=c++17 -O1 main.cpp -o ilot14 $(sdl2-config --cflags --libs)
  ./ilot14 --check      # validates every script
  SDL_VIDEODRIVER=dummy ./ilot14 --bot --nodraw --fast   # auto-plays all 31 days

SAVES: sdmc:/switch/Ilot14/  (3 slots + settings)

WHAT'S NEW IN v0.3.0
- Chapters: Ch1 = days 1-15, Ch2 = days 16-31, Ch3 locked until Day 31 is finished.
- Cutscenes (bars, walking, emotes) in Chapters 1, 2 and 3.
- Real animated elevator (doors, floor numbers, buttons).
- Dialogue auto-advances when finished (Settings > Auto-advance).
- Touch works in MENUS only. Tapping in-game shows "PLAY WITH JOY-CONS".
- Menu shortcuts: L/R chapter jump (Day Select), X random / Y reset (Customize), key repeat on D-pad.
- Customize your look, bot owners, "YOUR BOT" = Bolt.
- Old saves carry over (a .bak copy is made of each old save).

v0.4.0
- Chapter 1 = 31 days, Chapter 2 = 35 days, Chapter 3 = 40 days. All in ONE save slot; finishing a chapter continues into the next.
- Chapter 2 unlocks after Ch1 Day 31, Chapter 3 after Ch2 Day 35.
- New minigames: Memory Pads (simon), Sneak, Rhythm, Dodge arena, Defend lanes. Harder each chapter.
- More cutscenes. Touch warning is small, top-right.
- Saves from v0.2/v0.3 carry over (.bak copy kept).

v0.5.0 -> v0.6.0 M2 (Milestone 2)
- Chapter 4 preview, longer days (ch2 and ch3 much longer), Reghaia outside area:
  cable car -> El Madania cinema ("Do you love cinema ?"), Etusa bus -> school ("Teachers got yo back").
- Amir / Dalia / Gabriel rooms open. Tansaouti lives on the Special floor (S-003).
- Badges list, redeem codes (lore + custom endings), X = "say something", custom beef with IYKYK.
- New touch minigames: Whack, Pairs, Lights, Slide, Popcorn, Quiz. Timing / roundup removed.
- Local co-op: everyone picks a character in CO-OP (P1 = Amir, pads 2-4 / keyboard I J K L U O).
- All characters redesigned, more customization, new UI.
- Halloween prank: don't tell Gabriel numbers.
- v0.5.0 beef is with Adam and Amyas (reason left unknown).
- Canon update: Haydar (S-002), all NST/Tansaouti residents live on Special floor, Adam surnames, chapter 4 = "Never".
- Kids (Alicia 5, Abdullah 6, Jalil 4) talk like kids. Amir is tsundere toward Amyas and Adam B. Gabriel x Dalia dynamic.
- Logo intro (tap/A to skip). Extra deep floors removed; Chapter 3 now uses only the canon underground floors.
- Chapter 3 rebuilt (40 days, plain goals, no hidden elevator button). Chapter 4 'Never' is a 6-day BETA. All on canon floors.

v0.6.0 M2 (Milestone 2)
- Chapter 4 "Never" full (45 days), Chapter 5 "Safe Ascent" preview
- More customization (back items, face, accessories, UI themes), more lore, 4 new minigames
- Co-op: quick chat (L send, R next phrase), shared item pickup, no overlap
- More animated cutscenes, 14 logo intro

v0.6.1 (M5 prep)
- Cutscene camera: "zoom <scale> <frames> [cx cy]" script op
- Photo mode: Pause menu, press L, A saves a BMP to save/photos
- Outfit codes: Redeem screen shows your code; type another OUT code to load it

v0.6.2
- Amir, Gabriel, Amine redesigned from reference photos (hair, glasses, clothes)
- v0.6.3: Adam Bachouche redesigned from reference photo

v0.7.0 M1
- Chapter 5 "Safe Ascent" is now a full 40-day chapter (191 days total)
- Your phone: press Y in free roam to text the others, they reply (age-appropriate); new texts arrive during the day
- Accessibility: BIG TEXT, HIGH CONTRAST, hold Y to fast-forward dialogue
- 8 new cutscene animations (sway, bounce, clap, zoomies, twirl, sneak, dizzy, salute), more camera zooms
- Redesigned Amir, Gabriel, Amine, Adam Bachouche from reference photos

v0.7.1
- Phone chats are saved permanently (save/phone.dat) and kept between sessions

v0.8.0
- New event (Chapter 3: start of the last day. Chapter 4: one random day, picked once per save): Adam Chermatti calls Amir "GLLIT",
  then a fully animated stage cutscene of five original ILLIT-style girls plays, synced to the embedded NOT ME clip (nm_audio.hpp).
  No lyrics are shown. X skips after 1.5 s. Badge "Wrong Name, Right Beat" + ending entry "NOT ME" (redeem code GLLIT).
- After you have seen it, hold L and press R in free roam to replay it.
- Test on PC: ./ilot14 --illit-t 45 --shots out --shot-at 3 --frames 4   (renders the cutscene at 45 s)

v0.9.0
- Cut ~60 "collect the glowing lamps" fetch quests and ~370 filler minigames (every pairs game, every "got a minute? quick game" prompt,
  whack/lights/stack/sort/dash/balance/etc. that did not fit the scene). Only minigames tied to their scene remain (hornets, buzzer round,
  popcorn stand, desk puzzle, school quizzes, stage rhythm, picnic roundup...).
- Faster pacing: default text speed 2, waits 40% shorter, free-roam walk speed +40%.
- GLLIT event now: Ch3 start of the last day + Ch4 random day.
- Added icon.jpg. Version bumped to 0.9.0. build.yml sent separately (pinned devkita64:20260219).
- Character redesign: all people and cleaning bots redrawn (chars.hpp): rounded cartoon bodies with outlines, bigger heads, new eyes/brows/mouth,
  proper walk cycle, all 12 hairstyles / 9 tops / 20 accessories / 5 backs / 5 face extras redrawn. Same Look data, so saves and the customizer still work.
