# Start from a working game, then let kids change it

**Bottom line:** Kids aged 8–12 learn to code best when they **start from a working game, predict what it does, change it in small steps, and only then build their own**. The platforms that work for this age show **few icon blocks, a live preview and one-click "send to device"**. Kids Lab's design closely matches a proven setup: **MakeCode Arcade plus Microsoft TileCode** (a web editor plus a handheld that runs a fixed engine) with **Kodu's WHEN/DO rules**. The "train the snake from my own play" idea also has precedents. **Machine Learning for Kids' Pac-Man** learns a decision tree from the kid's moves, and **micro:bit CreateAI** trains on a laptop and runs the model offline on a microcontroller. The gaps: most controlled studies are of kids aged 11+, and I found **no research on Hebrew/RTL coding for children**, so treat age tiers and RTL choices as bets for the POC to test. Leading curricula keep **hands-on generative AI for ages 13+**.

Legend: **[Finding]** = sourced in the research notes. **[Inference]** = my design suggestion, not directly tested.

---

## 1. Kids learn by reading and changing code, not from a blank page

Blocks help novices, and starting with them causes no lasting harm after a later move to text ([Weintrop & Wilensky 2019](https://www.terpconnect.umd.edu/~weintrop/papers/Weintrop&Wilensky_2019_C&E.pdf)). Variables, loops and initialisation **must be taught explicitly**, because exploration alone doesn't teach them ([RPF review](https://www.raspberrypi.org/app/uploads/2021/11/Teaching-programming-in-schools-pedagogy-review-Raspberry-Pi-Foundation.pdf)). Physical devices raise motivation, but evidence that they improve learning is small-scale, and debugging on the device is harder ([Sentance et al. 2017](https://discovery.ucl.ac.uk/10088123/1/wipsce_microbit_author_copy_2017.pdf)).

### Use–Modify–Create and PRIMM
- **What it is:** UMC means: use a working program, modify it, then create your own. PRIMM means: Predict → Run → Investigate → Modify → Make. **[Finding]** UMC removed the "significant difficulty spike" of building from scratch ([SIGCSE 2020](https://par.nsf.gov/servlets/purl/10200190)). PRIMM improved outcomes for about 500 learners aged 11–14 ([PRIMM Quick Read](https://static.raspberrypi.org/files/curriculum/quickreads/11-Pedagogy_Summary_PRIMM_V4_2023.pdf)).
- **Concrete example:** The rules are `start → score = 0`, `eat → score +1`, `score = 5 → WIN`. Pairs predict the screen after 3 foods, run it, then ask "what if we delete the reset?" Next they make the win 10, and then invent their own scoring rule.
- **Picture:** No image URL in the notes.
- **Link:** [PRIMM Quick Read](https://static.raspberrypi.org/files/curriculum/quickreads/11-Pedagogy_Summary_PRIMM_V4_2023.pdf)
- **What it means for Kids Lab:** Every project opens with a playable template. Starter code that is "not mine" lowers anxiety. **[Inference]** Never show 8–9 year olds an empty rule table.

### Parsons puzzles and "Debug It"
- **What it is:** Kids get scrambled blocks, plus a decoy, to put in order, or a broken game to fix. **[Finding]** In a study of 199 sixth-graders, the Parsons group scored higher in less time ([NSF PAR](https://par.nsf.gov/servlets/purl/10644057), based on a snippet). Harvard's Scratch curriculum has a "Debug It!" activity in every unit ([Creative Computing](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)).
- **Concrete example:** Snake's 5 movement rules in a tray, plus a decoy `move` placed outside the tick loop. Or a bug hunt: "Why doesn't the score reset?"
- **Picture:** None in the notes.
- **Link:** [RPF review §1.8](https://www.raspberrypi.org/app/uploads/2021/11/Teaching-programming-in-schools-pedagogy-review-Raspberry-Pi-Foundation.pdf)
- **What it means for Kids Lab:** Every child ends with a working game on the handheld. Debugging becomes a game, not a failure.

### The variables learning path, and age tiers
- **What it is:** **[Finding]** Ages 8–10 progress **Data Storer → Data User → Variable User → Variable Creator** ([Rich & Strickland via RPF](https://www.raspberrypi.org/?p=82812)). The top misconceptions at ages 7–17 are about sequence and about a variable holding only one value ([Swidan et al. 2018](https://serg.ewi.tudelft.nl/publications/programming-misconceptions-for-school-students/)). Even after a Scratch course, 11–14 year olds still misread variables, loops and Boolean logic ([Grover & Basu 2017](https://www.sri.com/publication/education-learning-pubs/measuring-student-learning-in-introductory-block-based-programming-examining-misconceptions-of-loops-variables-and-boolean-logic/)).
- **Concrete example:** Contrast maths `xy = 45` with code `length = 45`. "Robot Boxes" uses paper boxes as variables.
- **Picture:** ![Levels of thinking for variables](https://www.raspberrypi.org/app/uploads/2023/01/image2.png)
- **Link:** [RPF seminar blog](https://www.raspberrypi.org/?p=82812)
- **What it means for Kids Lab:** Tier by level of thinking, not by age. Make the "score: 3" watcher visibly replace its old value, and write "set score to 0", not "=".

| Tier **[Inference]** | Typical kid | Rule-table concepts |
|---|---|---|
| 1. Mild | most 8–9 year olds | button events, `if touching food`, score +1, arrow icons (no negative numbers) |
| 2. Medium | strong 8–10 year olds (POC) | own variables (speed, lives), if/else, `>` `=`, x/y |
| 3. Spicy | strong 10–12 year olds | and/or, snake body as a list, random, read-only "see as text" |

---

## 2. Proven interfaces keep blocks few, show icons, and preview live

### Scratch 3
- **What it is:** The best-known block editor, built on Blockly, with 100+ blocks. In RTL languages the whole editor is mirrored ([Scratch forum](https://scratch.mit.edu/discuss/post/5022278)).
- **Concrete example:** A reported bug says Hebrew mode gives **wrong movement and coordinate logic** and a mirrored drag shadow ([scratch-gui #10067](https://vat.pages.dev/scratchfoundation/scratch-gui/issues/10067), status unconfirmed).
- **Picture:** ![Scratch 3 editor](https://commons.wikimedia.org/wiki/Special:FilePath/Scratch_3.0_editor.png)
- **Link:** [scratch.mit.edu](https://scratch.mit.edu)
- **What it means for Kids Lab:** Mirror the panels, **never the game directions**. **[Inference]** Arrow icons avoid ambiguity about which way "right" is.

### ScratchJr
- **What it is:** Scratch redesigned for ages 5–7. It cut 100+ blocks to **about 30**, made them **icon-based** and bigger, and shaped them like jigsaw pieces so syntax errors can't happen ([Flannery et al. 2013](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf)).
- **Concrete example:** "Move right 2" is an arrow plus a number, with no sentence to read.
- **Picture:** ![ScratchJr interface](https://commons.wikimedia.org/wiki/Special:FilePath/ScratchJr_Interface.png)
- **Link:** [scratchjr.org](https://www.scratchjr.org)
- **What it means for Kids Lab:** Icons first, with short Hebrew verbs as secondary labels.

### Code.org puzzles
- **What it is:** Small puzzles, each with a restricted toolbox and often a block limit. **[Finding]** Flat menus work up to about **10 blocks**. Parameters should be added in stages: fixed → choice → free ([Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf)).
- **Concrete example:** "Solve this maze in 5 blocks or fewer" pushes kids to discover loops.
- **Picture:** ![Hour of Code classroom](https://commons.wikimedia.org/wiki/Special:FilePath/DeLalio_hosts_Hour_of_Code_141212-M-FL273-032.jpg)
- **Link:** [studio.code.org](https://studio.code.org/s/coursef)
- **What it means for Kids Lab:** Show 6–10 blocks per task and unlock more over time. A rule table that doesn't scroll acts as a natural block limit.

### MakeCode Arcade, the closest analogue
- **What it is:** A web editor with a simulator that **mirrors the device runtime**, sprite and tile-map editors (which its authors call "absolutely essential"), and UF2 flashing to handhelds ([Moskal et al. FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf)).
- **Concrete example:** Tiles carry metadata such as "can sprites pass?". Pain points are bootloader mode, pairing, choosing the hardware, and **10–25 minute Chromebook downloads** ([forum](https://forum.makecode.com/t/download-file/25603)).
- **Picture:** ![Meowbit Arcade handheld](https://arcade.makecode.com/static/hardware/meowbit.png)
- **Link:** [arcade.makecode.com](https://arcade.makecode.com)
- **What it means for Kids Lab:** Make the preview pixel-exact to the device. **[Inference]** Send only the rule table and level data, never firmware.

### Microsoft TileCode
- **What it is:** Rule-based tile-game making that runs **on the Arcade handheld itself** ([TileCode docs](https://microsoft.github.io/tilecode/doc/download)).
- **Concrete example:** Copy one file to the "ARCADE" USB drive, and the device reboots into TileCode.
- **Picture:** ![TileCode on Meowbit](https://microsoft.github.io/tilecode/doc/pics/meowbitLoadScreen.jpg)
- **Link:** [microsoft.github.io/tilecode](https://microsoft.github.io/tilecode/)
- **What it means for Kids Lab:** "Fixed engine + kid's rules on cheap hardware" is a validated pattern.

### Kodu Game Lab
- **What it is:** Programs are **WHEN [sensor + filter] DO [verb + modifier]** rules, picked as tiles with no typing ([Wikipedia](https://en.wikipedia.org/wiki/Kodu_Game_Lab)).
- **Concrete example:** "WHEN see apple blue close-by DO move toward quickly."
- **Picture:** None verified in the notes.
- **Link:** [kodugamelab.com](https://www.kodugamelab.com)
- **What it means for Kids Lab:** This is the template for a rule row. **[Inference]** Light up the row that just fired, to show cause and effect.

### Bloxels
- **What it is:** A tile grid where **each colour is a behaviour**: red = hazard, yellow = coin, green = terrain ([Toy Insider](https://thetoyinsider.com/bloxels-review)). Reviewers found the app "steep" because it has little scaffolding ([SLJ](https://www.schoollibraryjournal.com/story/kids-create-video-games-with-bloxels-no-coding-required-slj-review)).
- **Concrete example:** Paint red tiles, and you have a spike pit with no code.
- **Picture:** None verified in the notes.
- **Link:** [bloxels.com](https://www.bloxels.com/tutorials/builder-modes)
- **What it means for Kids Lab:** Wall, food and poison look the same in every game.

### Tynker, Hopscotch, Gamestar Mechanic (warning signs)
- **What it is:** Reviewers called Tynker possibly "too overwhelming" ([Common Sense](https://www.commonsensemedia.org/website-reviews/tynker)). Kids find Hopscotch's open canvas "intimidating" ([Common Sense](https://www.commonsensemedia.org/app-reviews/hopscotch-hd)). Gamestar Mechanic's sequence is **play → repair → build** ([Wikipedia](https://en.wikipedia.org/wiki/Gamestar_Mechanic)).
- **Concrete example:** A Hopscotch tutorial says "Leave a trail" while the block says "Draw a trail", which confused beginners ([SLJ](https://www.schoollibraryjournal.com/story/hopscotch-app-introduces-kids-to-block-programming-slj-review)).
- **Picture:** None in the notes.
- **Link:** [tynker.com](https://www.tynker.com)
- **What it means for Kids Lab:** Lessons, the mascot and blocks must use identical words. Add escalating hints (Tynker shows a different hint per click).

---

## 3. Kids grasp AI best when they train it themselves

Children aged 6–10 often rate AI as **smarter than themselves** ([Druga et al.](https://www.media.mit.edu/posts/kids-ai-devices/)). Fifth and sixth graders imagine human-like AI or "pre-installed intelligence", and imprecise wording feeds these ideas ([Mertala et al. 2022](https://arxiv.org/abs/2311.16644v1)). Every major curriculum's answer is: collect data → train → test → find errors and bias → use the model. The **AI4K12 Five Big Ideas** ([AI4K12](https://ai4k12.org/)) give the vocabulary: a hand-written snake is Representation & Reasoning, a learned snake is Learning.

![AI4K12 Five Big Ideas](https://ai4k12.org/wp-content/uploads/2020/07/5BigIdeasWheel.png)

### Machine Learning for Kids: Pac-Man
- **What it is:** Kids play a Scratch Pac-Man. Their moves train a **decision tree**, and then they watch whether Pac-Man dodges the ghost ([teacher's notes](https://hmwebassets.s3.amazonaws.com/mfk/12/teachersnotes-pacman.pdf), based on a snippet).
- **Concrete example:** Play 5 games, train, then watch the AI play "like me".
- **Picture:** None in the notes.
- **Link:** [Worksheets](https://github.com/IBM/taxinomitis-docs/tree/master/project-worksheets/pdf)
- **What it means for Kids Lab:** Snake-from-my-play is this proven activity on a grid. No Snake version exists yet.

### micro:bit CreateAI
- **What it is:** Kids record their own movement data, then train, test and improve a model, which **runs offline on the micro:bit V2** ([guide](https://microbit.org/get-started/user-guide/microbit-createai/)). A 7–8 lesson unit covers **bias from gaps in the data** ([unit](https://microbit.org/teach/lessons/developing-ai-literacy-with-the-microbit/)).
- **Concrete example:** An exercise timer that counts the jumps it recognises.
- **Picture:** None in the notes.
- **Link:** [microbit.org/createai](https://microbit.org/createai/)
- **What it means for Kids Lab:** "Train on the laptop, run on the handheld" works in classrooms. Copy its lesson sequence.

### Code.org AI for Oceans and Cognimates
- **What it is:** In AI for Oceans (grade 3+), kids label fish to train a classifier, and learn that **more data doesn't automatically remove bias** ([code.org/oceans](https://code.org/oceans); [bias lesson](https://curriculum.code.org/csp-20/unit9/6/)). Cognimates (ages 7–14) has kids build a **Rock-Paper-Scissors bot that gets better at beating them** ([MIT Media Lab](https://www.media.mit.edu/posts/kids-teach-ai-a-little-humanity-with-cognimates/)).
- **Concrete example:** Label "fish" vs "trash", and the model sorts new images.
- **Picture:** None in the notes.
- **Link:** [code.org/oceans](https://code.org/oceans)
- **What it means for Kids Lab:** Make bias concrete: "I never went near walls, so my snake doesn't know walls."

### MENACE, the matchbox learner
- **What it is:** Unplugged reinforcement learning. One matchbox per position holds beads for moves. Wins add beads and losses remove them ([Wikipedia](https://en.wikipedia.org/wiki/Matchbox_Educable_Noughts_and_Crosses_Engine)). A primary school class used it ([YRDSB](https://www2.yrdsb.ca/node/4666)).
- **Concrete example:** Kids play Hexapawn against cups of tokens ([UW–Madison kit](https://education.mrsec.wisc.edu/hexapawn/)).
- **Picture:** None in the notes.
- **Link:** [MENACE](https://en.wikipedia.org/wiki/Matchbox_Educable_Noughts_and_Crosses_Engine)
- **What it means for Kids Lab:** **[Inference]** A "matchbox snake" uses the same table format as the other brains.

**[Inference] Three "brains" for one snake.** Each is a small lookup table that kids can read and that easily fits on the ESP32-S3. Tree and k-NN exporters for microcontrollers exist ([micromlgen](https://github.com/eloquentarduino/micromlgen); [emlearn](https://github.com/emlearn/emlearn)).

| Brain | How the kid makes it | What the kid sees |
|---|---|---|
| Rules | writes WHEN/DO rows | "my decision tree" |
| Imitation | plays; each of ~128 situations (food direction × danger × heading) stores its most common move | blank cells = "situations I never showed it" |
| Reward | the snake plays itself; eating adds beads, dying removes them | bead counts grow; play cups-and-tokens first |

End with a **snake tournament on the handhelds**. In lesson text, say the snake "looks up" its move, never that it "thinks" or "wants".

### Generative AI for under-13s
- **What it is:** **[Finding]** Raspberry Pi keeps hands-on generative AI for **13+** ([RPF](https://www.raspberrypi.org/blog/ai-education-resources-ai-awareness-day/)). Code.org's AI Tutor requires 13+ ([FAQ](https://support.code.org/hc/en-us/articles/40542019587213-AI-Tutor-FAQ)). Scratch Copilot (ages 7–12) boosted creative confidence but flagged **over-reliance** ([NSF PAR](https://par.nsf.gov/servlets/purl/10638838)).
- **Concrete example:** **[Inference]** The teacher runs one class prompt ("a dragon tile") on the projector, and kids pick or redraw the result.
- **Picture:** None.
- **Link:** [RPF "think first, prompt second"](https://www.raspberrypi.org/blog/encouraging-learners-to-think-first-prompt-second/)
- **What it means for Kids Lab:** No child chatbot accounts, and gameplay logs stay local or anonymous. Provider terms and COPPA were not checked against primary sources.

---

## 4. A strong year runs from guided builds to a public arcade

### Code.org CS Fundamentals
- **What it is:** 13–17 lessons per grade, **45 minutes each** (Warm Up → Main → Wrap Up). Unplugged lessons come right before new concepts, and the course ends with a **6-day project** (Explore → Design → Build → Revise → Present) ([Course F](https://curriculum.code.org/csf-19/coursef/)).
- **Concrete example:** The unplugged "Envelope Variables" lesson comes just before the online variables lessons.
- **Picture:** None.
- **Link:** [code.org/csf](https://code.org/csf)
- **What it means for Kids Lab:** Use the same lesson shape, with an unplugged opener for each new concept.

### Code Club 3-2-1 paths and the Arcade
- **What it is:** Each path has 3 **Explore** (guided), 2 **Design** (personalised) and 1 **Invent** project ([Code Club](https://codeclub.org/2022/01/27/go-on-a-coding-adventure-with-our-new-project-paths)). The 2026 arcade has six remixable starter games at **Levels 1–3** ([Code Club arcade](https://codeclub.org/2026/09/07/explore-the-code-club-arcade-six-brand-new-scratch-games-to-create-remix-and-play)).
- **Concrete example:** "Dino jump" (Level 1).
- **Picture:** ![Dino jump](https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2026/08/dino-jump.gif)
- **Link:** [Code Club arcade](https://codeclub.org/2026/09/07/explore-the-code-club-arcade-six-brand-new-scratch-games-to-create-remix-and-play)
- **What it means for Kids Lab:** Offer each template in Mild, Medium and Spicy versions.

### MakeCode "Whack-the-Mole" skillmap
- **What it is:** One Super-Beginner game in **4 playable steps**: a random mole → a hit plus a timer → animation and sound → multiplayer, ending with a badge ([skillmap](https://raw.githubusercontent.com/microsoft/pxt-arcade/master/docs/skillmap/mole.md)).
- **Concrete example:** Step 2: "overlap = +1, 30-second countdown."
- **Picture:** None.
- **Link:** [MakeCode educators](https://arcade.makecode.com/educators)
- **What it means for Kids Lab:** A strong game 2. Every lesson should leave a playable game.

### Harvard Creative Computing: showcase
- **What it is:** The final hackathon unit runs Pitch → Plan → Sprint → Feedback → Showcase ([CCC](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)). A real audience "focuses the objectives" ([Davis et al. 2013](https://richarddavis.github.io/assets/pdf/davisEducationArcadeCrafting2013.pdf)), but the evidence on motivation is anecdotal.
- **Concrete example:** Parents play 4th/5th graders' games at an evening showcase ([CSTA blog](https://csteachers.org/?p=5104)).
- **Picture:** None verified.
- **Link:** [Creative Computing](https://creativecomputing.gse.harvard.edu/guide/)
- **What it means for Kids Lab:** End the year with a **Kids Lab Arcade** on the handhelds.

**[Inference] A 10-month arc (~38 lessons).** Each lesson: warm-up/unplugged 5–10 min → demo 5 → build 20–25 → send to handheld and swap 5 → share 3–5.

| Months | Block | Lessons |
|---|---|---|
| 1 | Onboarding: grid, events, unplugged "human snake" | 3 |
| 1–2 | **Game 1: Snake** (state + tick loop) | 5 |
| 3 | **Game 2: Whack-a-Mole** (random, timer, score); the easiest, could go first | 4 |
| 4 | **Game 3: Catch the Fruit** (falling per tick, collisions, lives) | 4 |
| 5–6 | Design: remix any game, Mild/Medium/Spicy | 6 |
| 6–8 | AI unit: three-brain snake, bias, tournament | 8 |
| 9–10 | Invent capstone + Kids Lab Arcade | 8 |

Alternative: a **Pac-Man-lite chase** is the best fit for ML, because ghost behaviour is a per-tile target rule ([Pac-Man Dossier](https://www.gamedeveloper.com/design/the-pac-man-dossier)) that the kid's play could later replace. Sokoban, Tetris and Minesweeper suit 8–10 year olds poorly.

---

## Takeaways for Kids Lab

### Golden rule 1: A great, simple platform with few words
1. **Show 6–10 icon blocks per task in a flat, colour-coded strip, and unlock more over time.** [Finding]
2. **Use Kodu-style WHEN [icon] DO [icon] rows and fixed Bloxels-style tile meanings.** [Inference, from proven patterns]
3. **Mirror the panels for Hebrew, never the game directions.** Use arrows, not the words for "right" and "left". [Inference; the Scratch bug is a finding]
4. **Use identical wording in lessons, the mascot and the blocks, plus escalating hints.** [Finding]

### Golden rule 2: Real understanding of code logic, ML and AI
5. **Run every project as Use → Modify → Create, and every lesson as PRIMM, from a working game.** [Finding for ages 11–14; Inference for 8–10]
6. **Target misconceptions directly:** a step mode that lights the fired rule, a value-replacing watcher, "set" verbs, and recurring Debug-It games. [Inference built on findings]
7. **Tier by level of thinking (Mild/Medium/Spicy), with no negative numbers in Tier 1.** [Inference]
8. **Teach AI as three readable snake brains** (rules → imitation → reward), then a tournament and a bias discussion. [Inference modelled on ML for Kids, CreateAI and MENACE]
9. **Keep generative AI teacher-operated only.** [Finding: curricula draw a 13+ line]

### Golden rule 3: A smooth device experience
10. **One-click send of the rule table and level data only, with "ready / got it" screens on the device.** [Inference from MakeCode's pain points]
11. **Debug in a pixel-exact laptop preview, and play on the handheld.** [Finding]
12. **Swap devices after every project, and hold a parents' Kids Lab Arcade at year end.** [Finding: common practice; motivational evidence is anecdotal]

## Open questions to discuss
- **Generative AI under 13:** teacher-run only, a filtered no-account generator, or none? Provider terms and COPPA/Israeli privacy law still need checking against primary sources.
- **The other 2 games:** Whack-a-Mole + Catch the Fruit, or swap one for Pac-Man-lite to strengthen the AI unit?
- **Age tiers:** should the POC run Tier 2 only, and when do 11–12 year olds get a text view?
- **Hebrew/RTL:** with no research to lean on, should the first pilot lessons double as a usability test of the layout and block wording?
- **Kid data:** where do gameplay recordings live, and is parental consent needed?
- **Measurement:** most evidence is from ages 11+. What will the POC measure (for example, prediction scores and successful sends per lesson)?
