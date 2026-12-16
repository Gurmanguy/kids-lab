# 06 · Demo kit: the POC presentation

**What the audience should see:** a kid builds a game with rules, sends it to a real screen in one click, and every change to a rule shows up on the screen a second later.

Platform: **https://gurmanguy.github.io/kids-lab/platform/** in **Chrome or Edge** (Web Serial does not work in Safari or Firefox).
Direct links: `#w=6` = Whack-a-Mole mission 6 · `#lv=6` = Snake mission 6 · `?dark` = dark mode.

---

## 1. Before the talk (about 15 minutes)
- [ ] Laptop charged or plugged in; notifications off; other tabs closed.
- [ ] The screen connected to the laptop with the USB-C cable (a **data** cable). Take a spare cable.
- [ ] The microSD card is in the board.
- [ ] Close the Arduino tools and any serial monitor: only one program can use the screen's port.
- [ ] The screen has the latest software: open **https://gurmanguy.github.io/kids-lab/flash/** and click "עדכן את המסך" (the version shown there = the latest).
- [ ] Open the platform in Chrome and click **"חבר את המסך"** once. In Chrome's list, pick **"USB JTAG/serial debug unit (COM…)"** (a technical name, so you pick it, not the audience). From then on it stays paired.
- [ ] **Backup games on the screen:** send one Whack-a-Mole game (mission 6) and one Snake game (mission 6, with an obstacle rule), each with a name of its own. If USB fails during the talk, you play these from "המשחקים שלי".
- [ ] Delete leftovers: on the screen, **"ניהול"** → the trash button next to games you don't want to show.
- [ ] Open the platform at the menu (no `#…` in the address), ready to start.

## 2. The demo (about 4 minutes)
| Time | You do | They see |
|---|---|---|
| 0:00 | Menu → the Whack-a-Mole card | The 4-second intro, the project's opening screen |
| 0:20 | Open mission 3 ("נקודות"). Show the rule "נוגעים בחפרפרת → החפרפרת נעלמת", drag in "נקודות +1", press "הרץ" and hit a few moles | A rule = WHEN → DO; the goal ticks green, "המשימה הושלמה!" |
| 1:10 | **"שלח למסך"** | Both sides: "שולח את המשחק" → "בודק" → "קיבלתי!" with the green check; the new card glows in "המשחקים שלי" |
| 1:30 | Tap the new card to open the game, and hand the screen to someone to play | The same game, the hammer, the dizzy mole, "+1" |
| 2:00 | Drag a second "נקודות +1" into the same rule, send again | "עודכן על המסך!", the card says "עודכן". Tap it: every hit on the screen now shows "+2" |
| 2:45 | Snake mission 6: rule "הראש נוגע במכשול → נקודות −1", send, tap the card | On the screen: the snake hits a tree, a red burst, "−1" floats up, the score shakes |
| 3:30 | Back to "המשחקים שלי" on the screen | Each change was a real build of the kid's game, not a canned one |
| 3:50 | Close: "what you build is exactly what runs" | The parity test: every mission runs identically on the platform and on the screen |

## 3. If something goes wrong
| What happens | What to do |
|---|---|
| "המסך לא עונה" / the send fails | Unplug and plug in the cable, click "חבר את המסך", send again |
| The screen isn't in Chrome's list | Another program holds the port (Arduino, a serial monitor): close it. Or the cable is power-only: switch cables |
| The screen is black or stuck | Press **RESET** on the back of the board. The games on the card stay |
| "אין כרטיס זיכרון" on the screen | Push the card in until it clicks, press RESET |
| The platform got stuck | Reload the page (it starts fresh), then use the direct link (`#w=6`, `#lv=6`) |
| Nothing works | Play the backup games from "המשחקים שלי", and show the backup video |

## 4. Backup video (film on a phone, about 1 minute)
1. The platform: a rule being built in Whack-a-Mole mission 3.
2. Clicking "שלח למסך": the platform and the screen in the same shot, the bar and "קיבלתי!".
3. A hand playing on the screen: hits, "+1", gold, a bomb.
4. Changing a rule and sending again: "עודכן".
5. Snake on the screen: eating (yellow burst) and hitting an obstacle (red "−1").
6. "המשחקים שלי" with the cards.

## 5. Dry run
Run section 2 from start to finish **twice in a row** with the clock. If something gets stuck, fix it (or note the workaround) and run it again.
