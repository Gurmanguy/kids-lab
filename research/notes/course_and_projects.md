# Year-long kids coding / game-design course structure and tile-grid game projects (for Kids Lab)

Scope: ages 8–12 (strong 8–10s first), 45-min weekly lessons, ~35–40 lessons, no-code template + rule-table platform, 16x10 tile handheld at 2–10 ticks/s. Research date: Dec 2026. About 20 tool calls; some primary pages (Code.org PDFs, MakeCode skillmap pages, Raspberry Pi pathways) could not be fully rendered, and this is noted where it applies.

## Q1. How do established curricula structure a full year, and how is a 45–60 min session structured?

### Takeaway
Every major curriculum follows the same arc. Guided skill-building comes first, then personalised or remixed projects, and the year ends with an open-ended capstone over several sessions and a public showcase. Code.org lessons are explicitly 45 minutes, split into Warm Up, Main Activity and Wrap Up, with unplugged lessons placed before new concepts. A ~38-lesson Kids Lab year fits roughly two Code.org courses, or one Harvard Creative Computing pass (44 activities).

### Cited Findings
**Code.org CS Fundamentals (Courses A–F)**
- CSF has one course per grade, K–5: Course C is grade 2, D grade 3, E grade 4 and F grade 5. Each course has 13–17 lessons designed for 45-minute periods. — [Code.org Teaching CSF support article](https://support.code.org/hc/en-us/articles/26001058366093-Teaching-Computer-Science-Fundamentals-Courses-A-F); [code.org/csf](https://code.org/csf)
- Course F (2019 version) has 20 lessons grouped into units: Ramp Up, Variables, Data, For Loops, Internet, Sprites, Digital Citizenship, and End of Course Project. 7 of the 20 are unplugged (for example "Envelope Variables", "For Loop Fun", "The Internet" and three digital-citizenship lessons). The unplugged lesson usually comes right before the matching online skill-building lessons (Envelope Variables → Variables with Artist/Bee). — [curriculum.code.org/csf-19/coursef](https://curriculum.code.org/csf-19/coursef/)
- Lesson-plan template: Warm Up → (Bridging Activity) → Main Activity → Wrap Up → (Assessment) → (Extended Learning). — [curriculum.code.org/csf-19/coursef](https://curriculum.code.org/csf-19/coursef/)
- The End of Course Project in Course F runs over about 6 x 45-min days: Day 1 Explore Project Ideas, Day 2 The Design Process, Day 3 Build, Day 4 Revise (recommended for grade 5), Days 5–6 Present, plus an Extension Activity. — [curriculum.code.org/csf-19/coursef](https://curriculum.code.org/csf-19/coursef/)
- Course C moves from loops and events into algorithms and conditionals. Course E starts with a review (loops, events), then covers algorithms and nested loops. Course F covers different loop types, events, functions and conditionals. — [code.org/curriculum](https://code.org/curriculum); [code.org/educate/csf](https://code.org/educate/csf)
- Caveat: I could not render the current (2025–26) Code.org lesson pages or the Teacher Guide PDF (404 / compressed PDF). The lesson list above is from the 2019 public curriculum site.

**Harvard Creative Computing Curriculum (Scratch)**
- 7 units with 44 activities: Unit 0 Getting Started (6), Unit 1 Exploring/sequence (6), Unit 2 Animations/loops, events and parallelism (6), Unit 3 Stories (6), Unit 4 Games/conditionals, operators and data (6), Unit 5 Diving Deeper (6), Unit 6 Hackathon (8: Project Pitch, Project Planning, Design Sprint, Project Feedback, Project Check-In, Unfocus Group, Showcase Prep, Showcase). Each unit opens with an unplugged activity, for example "Programmed to Dance" and "Dream Game List". Every unit also has a "Debug It!" activity. — [Creative Computing Curriculum page](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)
- Recurring practices: a Design Journal (documenting process and reflections), Critique Groups for feedback on works in progress, and Scratch Studios for curating work. Teachers are told to "tinker with the choice and order of the activities". — [same](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)
- Framework: CT concepts (sequence, loops, parallelism, events, conditionals, operators, data) and CT practices (experimenting and iterating, testing and debugging, reusing and remixing, abstracting and modularizing). — [Creative Computing overview](https://creativecomputing.gse.harvard.edu/guide/)
- Image (Unit 4 Games map). The path is relative on the page; this absolute URL is constructed and unverified: https://creativecomputing.gse.harvard.edu/guide/images/unit-4-games_1.png — [source page](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)

**Raspberry Pi Foundation / Code Club project paths**
- Each path has 6 projects in a 3-2-1 shape: 3 "Explore" (step-by-step, new skills), 2 "Design" (practise the skills with personalised projects), and 1 "Invent" (meet a brief for a particular audience, applying the skills). — [Code Club blog, 2022](https://codeclub.org/2022/01/27/go-on-a-coding-adventure-with-our-new-project-paths); [Raspberry Pi blog](https://www.raspberrypi.org/blog/free-coding-resources-children-young-people-digital-making-independence/)
- Scratch paths: Introduction to Scratch (sprites, scripts, loops), More Scratch (broadcast, decisions, variables), Further Scratch (clones, my blocks, Boolean logic). Completed paths earn editable certificates. — [Code Club blog](https://codeclub.org/2022/01/27/go-on-a-coding-adventure-with-our-new-project-paths)
- Images: https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2022/01/space-talk.png?ssl=1 ; https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2022/01/certificates-1.png?ssl=1 — [source](https://codeclub.org/2022/01/27/go-on-a-coding-adventure-with-our-new-project-paths)
- In Sept 2026 Code Club launched the "Code Club arcade": six Scratch games at three levels. They are Dino jump (L1), Icing on the cake, Pizza party clicker, Dishwasher simulator and Watermelon drop (Suika-style merge, L2), and Duck island (L3, collisions and parallax). Each is a working starter to personalise, remix or reinvent. — [Code Club blog, 7 Sep 2026](https://codeclub.org/2026/09/07/explore-the-code-club-arcade-six-brand-new-scratch-games-to-create-remix-and-play). GIFs: https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2026/08/dino-jump.gif ; https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2026/08/watermelon.gif ; https://i0.wp.com/blog.codeclub.org/wp-content/uploads/2026/08/duck.gif

**MakeCode Arcade**
- Complete courses: AP CSP; Intro to CS with MakeCode Arcade (full year, high school); Code a Carnival (modular and differentiated, grades 5–12). — [arcade.makecode.com/educators](https://arcade.makecode.com/educators)
- The skillmaps come in a suggested order with difficulty ratings. The first five are labelled "Elem": Full of Stories, Whack-the-Mole, Talent Show, Save the Baby Dinos and Turkey Day, all "Super-Beginner/Beginner 1.5". Later ones run Burstin' Balloons → Monster Truck Racer → Save the Galaxy → Save the Forest → 80's Rockstar Maze (Intermediate 3) → Code an Adventure → Jungle Jump. — [arcade.makecode.com/educators](https://arcade.makecode.com/educators)

**Tynker**
- Game Design Studio 1 (grades 3–5, 14 lessons): a lesson page lists "45+ minutes" with a 5-minute warm-up and a 40+ minute activity block. Game Design 101 (grades 3–5, 18 lessons) has students build two complete games, alternating worked examples with DIY builds (Guessing Game, Find the Hidden Treasure, Create a Quiz). Game Design 102 has 24 lessons. — [Tynker Game Dev Studio 101h](https://www.tynker.com/camps/courses/game-development-studio-101h-half-day-camp?plan=all); [Tynker After-school Game Design 101](https://tynker.com/camps/courses/after-school-game-design-101)

**CSTA standards, Level 1B (grades 3–5), Algorithms and Programming**
- 1B-AP-08 compare and refine multiple algorithms; 1B-AP-09 variables; 1B-AP-10 sequences, events, loops, conditionals; 1B-AP-11 decompose problems; 1B-AP-12 modify or remix existing programs; 1B-AP-15 test and debug. — [CSTA revised standards PDF](https://csteachers.org/wp-content/uploads/2025/03/csta-k-12-computer-science-standards-revised.pdf); [WA OSPI A&P standards](https://ospi.k12.wa.us/sites/default/files/2022-12/cs-standardsalgorithmsprogramming.pdf)
- Caveat: CSTA has revised its standards (2025 revised PDF), and identifiers or wording may differ from the 2017 text quoted in secondary sources. — [WA OSPI crosswalk](https://ospi.k12.wa.us/sites/default/files/2022-12/Crosswalk_3-5.pdf)

### Inferences
- Suggested Kids Lab arc (~38 lessons), drawn from the patterns above:
  - Term 1: onboarding plus Snake as a 3–4 lesson "Explore" project (guided).
  - Then two more guided projects (Explore).
  - Term 2: remix/personalise projects (Design) and an ML unit.
  - Term 3: a 6–8 lesson "Invent" capstone ending in an arcade-day showcase. This mirrors Code Club 3-2-1, Harvard Unit 6 and Code.org's 6-day end project.
- Suggested 45-min session template:
  - Warm-up / unplugged: 5–10 min. Example: kids act out Snake on a floor grid ("Programmed to Dance" style).
  - Mini-lesson/demo: 5 min.
  - Build in the platform: 20–25 min.
  - Send to the handheld and playtest swap: 5 min.
  - Wrap-up share / reflection: 3–5 min.
- The rule table maps directly onto CSTA 1B-AP-10 (events and conditionals: "when snake hits wall → game over"), and score/speed settings cover 1B-AP-09 (variables). Template remixing is 1B-AP-12. A "Debug It!"-style broken game per project would cover 1B-AP-15.

### Gaps
- I could not access current 2025–26 Code.org lesson pages or the Teacher Guide PDF, so the lesson list above is from the 2019 public site.
- MakeCode skillmap step details were only partially retrievable (Whack-the-Mole only, below).
- I could not open Raspberry Pi pathway pages (empty render), so Design/Invent project titles are missing.

## Q2. How do they handle mixed ability in one class?

### Takeaway
Three common mechanisms appear: tiered choice of starter projects (Mild/Medium/Spicy, Code Club Levels 1–3, MakeCode difficulty ratings), optional "Extended Learning"/extension activities after the core task, and pair programming with an "ask a partner before the teacher" norm. Evidence for pair programming at elementary age is thinner than for older students.

### Cited Findings
- Code.org lesson plans include optional "Extended Learning" sections, and the end project has an "Extension Activity". — [curriculum.code.org/csf-19/coursef](https://curriculum.code.org/csf-19/coursef/)
- Code.org CSF materials recommend pair programming wherever possible, and an "ask your partner before the teacher" norm. — [CSF Curriculum Guide 2018](https://code.org/curriculum/docs/csf/CSF_Curriculum_Guide_2018_smaller.pdf); [Code.org CSF guide](https://code.org/files/CSF_CoursesA-F_Curriculum_Guide.pdf)
- A teacher-authored lesson plan gives three Scratch starters labelled Mild (Letter Logo), Medium (Lightning Cloud) and Spicy (Sunset). This is not an official Code.org document. — [Google Doc lesson plan](https://docs.google.com/document/d/1vb34_vp8bDpTyl-vI8nbub_g3Cr0DMqYhXefyaEU-cg/export?format=pdf)
- Code Club arcade games are labelled Level 1/2/3, and MakeCode skillmaps carry difficulty ratings (1.5–3 out of 5). — [Code Club arcade](https://codeclub.org/2026/09/07/explore-the-code-club-arcade-six-brand-new-scratch-games-to-create-remix-and-play); [MakeCode educators](https://arcade.makecode.com/educators)
- MakeCode's "Code a Carnival" is described as a "modular, differentiated" set of activities. — [MakeCode educators](https://arcade.makecode.com/educators)
- Harvard CCC suggests teachers pick activities that "cater to your students' specific needs and interests". It has no formal tiering. — [CCC curriculum](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)
- Pair programming research:
  - Lewis (2011, *Computer Science Education* 21(2)) asked whether pairing beats other collaboration for young students.
  - Denner et al. (2014) found computational-thinking gains for middle schoolers, especially less-experienced ones.
  - In a fifth-grade study, students preferred side-by-side programming on two computers over one shared computer.
  - Two-computer configurations showed better conceptual understanding in one study.
  - — [NSF PAR: Comparison of two pair programming configurations for upper elementary](https://par.nsf.gov/biblio/10166646); [NSF PAR 10251734](https://par.nsf.gov/biblio/10251734)
  - One source notes that research for the elementary age group is scarce. — [NSF PAR 10167161](https://par.nsf.gov/biblio/10167161-interface-design-collaborative-computer-science-learning-environment-elementary-aged-students)

### Inferences
- Kids Lab has one laptop and one handheld per kid, so the "two-computer pairing" model fits naturally: partners sit side by side and playtest each other's handheld builds.
- A tiered rule-table checklist per project works well with templates:
  - Mild: change settings (speed, colours, icons).
  - Medium: add 1–2 rules.
  - Spicy: add a level progression or new win condition.
- Fast finishers get "challenge cards". Strong 8–10s can be "helpers" (Code.org's "ask 3 before me").

### Gaps
- I found no official Code.org source using "Mild/Medium/Spicy". It appears to be a teacher convention.
- I could not retrieve full Lewis/Denner/Shoop results.

## Q3. Grid / tick-based game project ideas: concepts taught, rule-table variations, fit for 8–10, and ML pairing

### Takeaway
The best candidates for the next two projects after Snake teach different concepts. **Whack-a-Mole** teaches randomness, timers and score; it is the easiest and is a MakeCode beginner skillmap. **Catch the Fruit** teaches falling movement per tick, collisions and lives. A **Chase/Pac-Man-lite with an AI enemy** is the strongest fit for an ML unit, because ghost behaviour is already defined as simple per-tile target rules that a kid can read, and later replace with "learned" behaviour.

### Cited Findings
- MakeCode's "Whack-the-Mole" skillmap (Super-Beginner) scaffolds one game in 4 steps:
  1. Mole Hunt: a sprite appears at random.
  2. Hammer Time: overlap gives points, plus a countdown timer.
  3. Get Animated: sound, animation and buttons.
  4. Play with Friends: becomes a multiplayer chase.
  - A certificate and badge come at the end. — [pxt-arcade skillmap source](https://raw.githubusercontent.com/microsoft/pxt-arcade/master/docs/skillmap/mole.md); [MakeCode educators](https://arcade.makecode.com/educators)
- "Save the Baby Dinos" (a collector game) and "80's Rockstar Maze" (a maze with a timer and fans to avoid, Intermediate) are skillmaps that resemble catch/collect and maze-chase games. — [MakeCode educators](https://arcade.makecode.com/educators)
- Pac-Man ghost AI is tile-based:
  - Each ghost picks a *target tile* and moves toward it.
  - Modes are Chase, Scatter (each ghost targets a corner) and Frightened.
  - Chase targets differ per ghost. Blinky targets Pac-Man's tile, Pinky targets 4 tiles ahead, and Clyde chases when more than 8 tiles away, otherwise retreats.
  - Mode switching is timer-driven. — [Game Developer: The Pac-Man Dossier](https://www.gamedeveloper.com/design/the-pac-man-dossier); [Chad Birch excerpt](https://old.rhizome.org/editorial/2011/may/03/recommen-reading-understanding-pac-man-ghost-behav)
- Kid-facing "AI learns from your play" precedent: MIT App Inventor's Rock-Paper-Scissors tutorial builds an opponent that observes the user's choices and learns them with a Markov model to beat the player. — [MIT App Inventor RPS](https://appinventor.mit.edu/explore/resources/ai/rock-paper-scissors). A Seesaw "Man vs Machine Learning" RPS activity (grades 6–8) frames the same idea. — [Seesaw](https://app.seesaw.me/activities/mlgpjq/man-vs-machine-learning-rock-paper-scissors). Most other kids' ML-game resources (Teachable Machine, Machine Learning for Kids) train gesture or image classifiers rather than player-adaptive agents. — [Digital Technologies Hub](https://www.digitaltechnologieshub.edu.au/teach-and-assess/classroom-resources/lesson-ideas/rock-paper-scissors-ai/); [CodeWeek Play Against AI](https://codeweek.eu/challenges/play-against-ai)

### Inferences (design analysis for the Kids Lab handheld; not from a single source)
| Game | Core concepts | Rule-table variations | Fit for 8–10 | ML pairing |
|---|---|---|---|---|
| Snake (chosen) | direction state, tick loop, growth/list, self-collision | speed-up per apple, wrap vs wall-death, poison food, obstacles | High | Low–medium (an AI snake rival could learn food paths) |
| Whack-a-Mole | randomness, timers, events (touch), score | mole stay-time, golden mole x3, bomb tile −1, levels speed up | Very high; easiest, ideal for project 2 or as an onboarding project | Medium: a "smart mole" learns which holes the kid watches least |
| Catch the Fruit | per-tick gravity (row+1), collision, lives, spawn rate | fruit types/points, rotten fruit, basket width, speed per score | Very high | Medium: dropper learns where the kid usually stands |
| Frogger/road crossing | lanes moving at different tick rates, safe vs danger tiles, win tile | lane speed/direction, logs, number of lives | High | Low |
| Maze / dungeon crawler | coordinates, walls, keys/doors (conditionals), level design | key-door pairs, traps, timer, exit | High; level design is very creative | Medium |
| Sokoban | push rules, planning, undo, win condition | level layouts, ice tiles, goals | Medium; puzzle design is hard for 8yo | Low |
| Pac-Man-lite / tag-chase | enemy AI (target tile), modes, power-ups | enemy speed, # enemies, chase vs scatter, power pellet duration | High if 1–2 enemies | **Best**: the enemy learns the kid's routes and habits (e.g., "kid turns left 70% at junctions") |
| Minesweeper-lite | neighbour counting, logic, reveal | grid size, mine count | Medium; abstract for 8 | Low |
| Tetris-lite | rotation, line clear, grid arrays | piece set, speed | Low–medium; complex templates | Low |
| Simon memory | sequences, lists, growing pattern | colours/tiles count, speed | High; turn-based, short | Medium (AI that picks the patterns the kid fails most) |
| Flappy-on-a-grid | gravity per tick, gaps | gap size, pipe speed | High but twitchy at 2–10 ticks/s | Low |

- Recommendation for the POC trio, with three distinct concept clusters:
  1. Snake: state + tick loop.
  2. Whack-a-Mole: random + timer + touch events (easiest; validated by MakeCode as a beginner game).
  3. Catch the Fruit: gravity per tick + collisions + lives.
  - If an ML unit is planned, a **Chase/Pac-Man-lite** is the natural 4th project. Its rule table can be "enemy moves toward target tile" first; then the kid "trains" the enemy by playing, and the enemy records frequent kid moves per tile (a Markov table, like the App Inventor RPS model).
  - Catch the Fruit and Whack-a-Mole can also have a simple "learning" variant (the dropper or mole adapts to where the kid is), which makes a lighter ML bridge.

### Gaps
- I found no published curricula built specifically on tile-grid handhelds at 2–10 ticks/s. The fit judgements above are inferences.
- I found no direct image URLs of MakeCode skillmap game screenshots (the skillmap pages render client-side).

## Q4. How are single game projects scaffolded over several sessions, and what is the effect of showcases on motivation?

### Takeaway
One game is scaffolded as 3–6 small, playable increments: core mechanic → scoring/timer → polish (art/sound) → twist/extension. The arc ends with sharing and a certificate. Year-end showcases (hackathon showcase, arcade, family night) are standard, but the evidence on their motivational effect is mostly practitioner reports, not controlled studies.

### Cited Findings
- Scaffolding examples:
  - MakeCode Whack-the-Mole: 4 steps, each producing a playable game, ending with a certificate. — [pxt-arcade mole.md](https://raw.githubusercontent.com/microsoft/pxt-arcade/master/docs/skillmap/mole.md)
  - Code.org end project: Explore ideas → Design → Build → Revise → Present (6 x 45 min). — [curriculum.code.org/csf-19/coursef](https://curriculum.code.org/csf-19/coursef/)
  - Harvard Hackathon: Pitch → Planning → Design Sprint → Feedback → Check-in → Unfocus Group → Showcase Prep → Showcase. — [CCC curriculum](https://creativecomputing.gse.harvard.edu/guide/curriculum.html)
  - Code Club arcade: a working starter that kids personalise, remix and reinvent. — [Code Club arcade](https://codeclub.org/2026/09/07/explore-the-code-club-arcade-six-brand-new-scratch-games-to-create-remix-and-play)
- Showcase examples:
  - A teacher held an evening lab showcase where 4th/5th graders and parents played Scratch games. The teacher reported that it motivated students toward follow-up projects (anecdotal). — [CSTA blog](https://csteachers.org/?p=5104)
  - FIU Coding Clubs Showcase (families play kids' Scratch games). — [FIU](https://www.cis.fiu.edu/fiu-coding-clubs-showcase/)
  - Family Code Night and Scratch Virtual Family Creative Coding Night formats. — [NAESP Family Code Faire](https://naesp.org/?p=37415); [Scratch Foundation](https://scratchfoundation.org/learn/learning-library/virtual-family-creative-coding-night)
  - "Game On Arcade" Scratch discussion. — [MIT Learning discuss](https://discuss-learn.media.mit.edu/t/game-on-arcade/1083)
  - The Scratch Arcade: sustained design for real audiences in a carnival format. — [Rutgers CESP](https://cesp.rutgers.edu/product/the-scratch-arcade%3A-deeper-learning-%26-authentic-engagement-through-sustained-design-%26-collaboration)
- Authentic audience: a 2013 paper on school game-design arcades argues that "having an explicit audience for whom the entire school must prepare is a way to focus the objectives and activities". — [Davis et al. 2013, arcade crafting](https://richarddavis.github.io/assets/pdf/davisEducationArcadeCrafting2013.pdf)
- Certificates and badges are used as completion moments: Code Club path certificates and MakeCode skillmap badges. — [Code Club blog](https://codeclub.org/2022/01/27/go-on-a-coding-adventure-with-our-new-project-paths); [pxt-arcade mole.md](https://raw.githubusercontent.com/microsoft/pxt-arcade/master/docs/skillmap/mole.md)

### Inferences
- Each Kids Lab project could take 3–4 lessons:
  - L1: play the template, then unplugged, then change settings.
  - L2: add or modify rules, then send to the handheld.
  - L3: twist + "Debug It" + peer playtest.
  - L4 (optional): mini-showcase.
- The handheld makes "mini arcade" moments cheap (kids swap devices at the end of every project). A year-end "Kids Lab Arcade" with parents, where every handheld runs the kid's capstone, mirrors the Harvard and Code.org showcases.

### Gaps
- I found no controlled studies quantifying the motivational effect of showcases for ages 8–12. The evidence is anecdotal or practitioner-based.
