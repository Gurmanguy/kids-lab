# UI/UX of existing kids' coding and game-making platforms: lessons for Kids Lab

Research date: 2026-12-02. Scope: Scratch 3 / ScratchJr, Code.org, MakeCode Arcade (+ handhelds, TileCode), Tynker, Hopscotch, Kodu, Bloxels, Gamestar Mechanic. Note on method: some web pages could not be fetched (several makecode.com doc URLs returned 404), so a few well-known facts are listed under Gaps rather than stated without a source.

## Platform profiles (what the UI looks like, what works, what overloads, images, links)

### Takeaway
The platforms closest to Kids Lab are MakeCode Arcade (a web editor with a simulator and asset editors that flashes handhelds over USB) and the rule-based tools: Kodu's WHEN/DO tiles, Bloxels' colour-coded grid and Microsoft TileCode. The pattern that keeps coming back is a small, icon-heavy, colour-coded toolbox with a live preview. Open-ended canvases and big menus are where kids get stuck.

### Cited Findings

**Scratch 3 (scratch.mit.edu): active**
- UI: block palette by category on the left, script canvas in the middle, stage plus sprite list on the right. The editor is built on Google Blockly, as MakeCode is. Source: [Moskal et al., FDG'21 MakeCode Arcade paper](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf) ("Scratch [14], which uses Blockly"; "the Arcade programming experience is modern and comparable to Scratch").
- Scratch has 100+ blocks, and the ScratchJr team saw that as too many for young children. ScratchJr cut it to about 30. Source: [Bers lab / ScratchJr design material, via the IDC 2013 paper "Designing ScratchJr"](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf).
- RTL: in RTL languages the whole Scratch editor is mirrored ("the entire interface is flipped to make it seem natural to Arabic, or other right-to-left readers"). Source: [Scratch forum](https://scratch.mit.edu/discuss/post/5022278).
- Screenshots (Wikimedia Commons, direct-embeddable redirect URLs):
  - Editor: https://commons.wikimedia.org/wiki/Special:FilePath/Scratch_3.0_editor.png (file page: https://commons.wikimedia.org/wiki/File:Scratch_3.0_editor.png)
  - Paint editor: https://commons.wikimedia.org/wiki/Special:FilePath/Scratch_Paint_Editor.png
- Link: https://scratch.mit.edu

**ScratchJr (scratchjr.org): active, ages 5–7**
- Designed for "five to seven year old children". The paper notes that graphical environments "may simplify syntax difficulties but are often text-heavy, posing another challenge for pre- and early-readers". Source: [Flannery et al., IDC 2013](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf).
- Blocks were cut from 100+ to about 30, made icon-based so non-readers can use them (words kept for readers), and enlarged for young children's motor skills. Source: [IDC 2013 paper / Bers lab design material](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf).
- Blocks look like jigsaw pieces whose shapes match their syntax, so a syntax error is impossible. Source: [Portelance 2015, "Constructing ScratchJr"](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/Portelance-2015-Constructing-ScratchJr.pdf).
- Design principle: "Low Floor and (Appropriately) High Ceiling". Source: [Blake-West & Bers 2023, IJCCI](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2023/07/ScratchJr-design-in-practice-Low-fl_2023_International-Journal-of-Child-Com.pdf).
- The early proposal noted that Scratch's menus and drag-and-drop asked too much of young children, and planned a developmentally appropriate interface with touch as well as keyboard and mouse. Source: [Resnick et al., ScratchJr proposal draft](https://web.media.mit.edu/~mres/papers/ScratchJr-draft.pdf).
- Screenshot: https://commons.wikimedia.org/wiki/Special:FilePath/ScratchJr_Interface.png (file page: https://commons.wikimedia.org/wiki/File:ScratchJr_Interface.png)
- Link: https://www.scratchjr.org

**Code.org (Hour of Code, Sprite Lab, Game Lab, Minecraft, Dance Party): active**
- The New Project menu still lists Sprite Lab, Game Lab, App Lab, Web Lab, Music Lab, Python Lab, Artist, Dance Party and "Mix & Move with AI". Source: [studio.code.org course pages](https://studio.code.org/s/coursef). I found no retirement notice for Game Lab. Its description says it was made for the CS Discoveries course. Source: [code.org/gamelab](https://code.org/gamelab).
- Sprite Lab is being moved to the newest Google Blockly. It is "the main lab in CS Fundamentals Courses E and F". Source: [Code.org support](https://support.code.org/hc/en-us/articles/22382847481869-Sprite-Lab-Moving-to-New-Google-Blockly).
- For 2024–25, Code.org added new Sprite Lab blocks and a 5-hour elementary Game Design module built on Sprite Lab. Source: [Code.org 2024–25 curriculum updates](https://codeorg.medium.com/ai-game-design-and-more-in-code-orgs-2024-25-curriculum-updates-caff691935ad).
- Puzzle model: a series of small "microworld" puzzles, each with a restricted toolbox and often a limit on the number of blocks. Pelánek & Effenberger analyse Code.org Course A/E and the Hour of Code Moana, Minecraft Voyage Aquatic and Anna & Elsa activities as examples. Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).
- Deprecated content: CS in Algebra was retired in favour of Bootstrap: Algebra. Source: [Code.org deprecated courses list](https://support.code.org/hc/en-us/articles/16268528601101-List-of-Deprecated-or-Non-Supported-Code-org-Courses).
- Image: a Commons photo of a classroom Hour of Code session (not a UI screenshot): https://commons.wikimedia.org/wiki/Special:FilePath/DeLalio_hosts_Hour_of_Code_141212-M-FL273-032.jpg. The logo is at https://commons.wikimedia.org/wiki/File:Code.org_logo.svg
- Links: https://code.org, https://studio.code.org/s/minecraft

**Microsoft MakeCode Arcade (arcade.makecode.com): active, the closest analogue to Kids Lab**
- Layout: simulator at the top left, Blockly toolbox, then the canvas. "the first six categories are the game engine APIs, while the remaining categories are programming constructs". Source: [Moskal et al., FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- Switching between blocks and code: users can toggle to the TypeScript editor, which "it's labelled JavaScript for marketing reasons". The toolbox stays available there, and kids can drag code snippets into the text. Code that blocks cannot represent (for example, a class) shows up as a "greyed-out block". "All code created in the Blocks editor can be modified in the TypeScript editor." Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf). (Python is offered as well; see Gaps.)
- Asset editors: an Assets view holds images, tile maps, animations and a gallery. The image editor opens directly from a block or line of code through a paint icon. The authors call "a simple but powerful UI for creating/modifying images, tile maps, and animations" "absolutely essential, as users will spend a lot of time crafting game assets". Tile map entries are indices into a set of images plus metadata, "e.g. whether or not sprites can pass through it". Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- Tile map editor: per-map tile limit raised to 256 (from 16), with tiles visible directly on the map. Source: [MakeCode forum announcement](https://forum.makecode.com/t/news-upcoming-tilemap-editor-for-arcade/839). Walls are a separate layer: pick the wall icon and the pencil, and use the eraser to remove. Source: [Kiki's Corner tutorial](https://medium.com/kikis-corner/using-tilemaps-in-makecode-arcade-857f47b539be). Newer blocks "set tiles as walls without changing the image". Source: [Arcade course](https://arcade.makecode.com/courses/csintro2/tilemap/intro).
- Simulator: runs in an iframe and mirrors the C++ runtime. It draws the 160×120 screen and maps mouse and keyboard to the d-pad and A/B. Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- Hardware: the handheld spec targets a low-resolution screen of 160×120 (3:4), with at least 96 KB RAM and 512 KB flash. Five companies made seven compatible handhelds. Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf). Current boards include Meowbit (Kittenbot), Retro Arcade (Elecfreaks), TinkerGen GameGo, Kitronik ARCADE / ARCADE Max, Adafruit PyBadge / PyGamer / EdgeBadge, BrainPad Arcade, Ovobot Xtron Pro, TomatoCube, and micro:bit V2 with an Arcade shield ("The micro:bit acts like a game cartridge"). Source: [arcade.makecode.com/hardware](https://arcade.makecode.com/hardware).
- How a game gets onto the device:
  - UF2 drag-and-drop: "All these MCUs ... expose a virtual USB drive when connected to a computer. The PXT framework compiles a user's program to a binary, which can be copied to that drive ... handled by a bootloader ... [which] takes care not to overwrite itself." Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
  - PyBadge/PyGamer specifics: a "BADGEBOOT" drive appears, and Adafruit says to update the bootloaders first. Source: [Adafruit Learn](https://learn.adafruit.com/makecode-arcade-pixel-art-sprites/update-the-pybadge-pygamer-bootloader).
  - Pairing flow: Download, then "pair your arcade" prompt, or the "…" menu next to Download, Pair device, Download again. Kids also have to pick their hardware model when asked. Sources: [Adafruit Learn](https://learn.adafruit.com/gone-fishing-game/load-a-makecode-game-on-pygamer-pybadge); [MakeCode forum](https://forum.makecode.com/t/download-file/25603).
  - Friction: Chromebook downloads reported at "10-25 min.", and failed downloads that ask to re-pair. Source: [MakeCode forum](https://forum.makecode.com/t/download-file/25603).
- Images (official, relative paths resolved from https://arcade.makecode.com/hardware):
  - https://arcade.makecode.com/static/hardware/meowbit.png
  - https://arcade.makecode.com/static/hardware/pygamer.jpg
  - https://arcade.makecode.com/static/hardware/xtronpro.png
  - Commons photo of a Meowbit: https://commons.wikimedia.org/wiki/Special:FilePath/Kittenbot_meowbit.jpg
- Educator view: Common Sense Education reviews "Microsoft MakeCode" as a whole, not Arcade on its own ([review page](https://www.commonsense.org/education/reviews/microsoft-makecode)). A teacher review says the mix of Minecraft, retro arcade and robots draws students in ([teacher review](https://www.commonsense.org/education/reviews/microsoft-makecode/teacher-reviews/5111324)). I could not read the rating text.
- Link: https://arcade.makecode.com

**Microsoft TileCode: rule-based game making on the Arcade handheld itself (very relevant)**
- "Design, Code, and Play Games on MakeCode Arcade Devices". It installs as a single UF2. Steps: turn the device off, connect micro-USB, turn it on so it goes into file-copy mode and shows up as an "ARCADE" drive, copy arcade.uf2, and "the Arcade device will reboot and you should see the TileCode home screen". Source: [TileCode download doc](https://microsoft.github.io/tilecode/doc/download).
- Images: https://microsoft.github.io/tilecode/doc/pics/bootloaderScreens.jpg, https://microsoft.github.io/tilecode/doc/pics/fileCopy.jpg, https://microsoft.github.io/tilecode/doc/pics/meowbitLoadScreen.jpg
- Link: https://microsoft.github.io/tilecode/

**Tynker (tynker.com): active, commercial**
- Common Sense Media (8+): Tynker "does a lovely job of inviting kids in, especially younger users", with "colorful and fun dashboards and plenty of cute characters". It also warns the experience "may be too overwhelming". Source: [Common Sense Media](https://www.commonsensemedia.org/website-reviews/tynker).
- Tynker Junior (5+) is described as "a great coding intro for little kids". Source: [Common Sense Media](https://www.commonsensemedia.org/app-reviews/tynker-junior).
- Hints: in Tynker's puzzle activities "each time you click the Hints button, you will see a different hint". Teachers also get full solutions. Source: [Tynker Puzzle teacher guide](https://WWW.TYNKER.COM/hour-of-code/tynker-puzzle-teacher-guide.pdf).
- Kid reviews complain of "restrictive capabilities", "lost progress" and "limited education". Source: [Common Sense kid reviews](https://www.commonsensemedia.org/website-reviews/tynker/user-reviews/child).
- No freely licensed screenshot found. Link: https://www.tynker.com

**Hopscotch (iPad/iPhone): active**
- Common Sense Media calls it "a solid choice for introducing mobile device users to the world of coding", and says it works best with parent scaffolding. Kids "may find the open options for creation intimidating and need to see some examples for inspiration", and "may get frustrated with the limits of the app". Source: [Common Sense Media, Hopscotch](https://www.commonsensemedia.org/app-reviews/hopscotch-hd).
- SLJ: a tutorial video said "Leave a trail" while the block in the app is called "Draw a trail". The reviewer found this kind of mismatch confusing for beginners. Source: [School Library Journal](https://www.schoollibraryjournal.com/story/hopscotch-app-introduces-kids-to-block-programming-slj-review).
- No freely licensed screenshot found. Link: https://www.gethopscotch.com

**Kodu Game Lab (kodugamelab.com): Windows only, low activity**
- Programs are WHEN/DO rules: WHEN = sensor plus optional filters, DO = verb plus optional modifiers. The example is "WHEN see apple blue close-by DO move toward quickly". Indenting a rule ties it to the condition of the rule above. Programming is done by picking tiles, not typing. Gamepad buttons are also WHEN tiles. Last stable release: 1.6.18.0 (9 Apr 2023), with "occasional updates". Source: [Wikipedia: Kodu Game Lab](https://en.wikipedia.org/wiki/Kodu_Game_Lab).
- Programs are made of pages, pages are made of rules, and rules are made of conditions and actions. Source: [Microsoft Research Kodu project](https://www.microsoft.com/en-us/research/project/kodu/).
- No Commons screenshot found. Link: https://www.kodugamelab.com

**Bloxels (bloxels.com): app and kit still documented, status unconfirmed**
- Each colour has a fixed meaning: a physical 13×13 board with 320 blocks in 8 colours, where red = hazard, yellow = coin, green = terrain, and other colours are enemies, explosions, story blocks and power-ups. Kids photograph the board to import a room, with no Bluetooth or cable. Sources: [SLJ review](https://www.schoollibraryjournal.com/story/kids-create-video-games-with-bloxels-no-coding-required-slj-review); [Toy Insider](https://thetoyinsider.com/bloxels-review); [The Next Web](https://thenextweb.com/news/star-wars-bloxels-masterfully-combines-video-games-and-building-blocks).
- App modes: Games, Characters, Art, Backgrounds, plus an Arcade for publishing. Source: [Bloxels builder modes](https://www.bloxels.com/tutorials/builder-modes).
- Weak points: SLJ found "the learning curve a bit steep" because of minimal explanation and little scaffolding. One family scored the board 4.9/5 but the app 3.5/5. Sources: [SLJ](https://www.schoollibraryjournal.com/story/kids-create-video-games-with-bloxels-no-coding-required-slj-review); [Toy Insider](https://thetoyinsider.com/bloxels-review).
- Common Sense Education review page: https://www.commonsense.org/education/reviews/bloxels-edu (I did not read its text).

**Gamestar Mechanic: Flash site shut down 31 Dec 2020, now a desktop app**
- The model is quest first: kids play, repair and then build games, and earn sprites to use in their own games in the Workshop. Games are published to Game Alley for feedback. The website closed when Flash was deprecated, and a Windows/macOS app was released on 15 Dec 2020. Source: [Wikipedia: Gamestar Mechanic](https://en.wikipedia.org/wiki/Gamestar_Mechanic).

**Roblox / Minecraft Education:** not researched in depth (out of the core scope). Code.org's Minecraft Designer course: https://studio.code.org/s/minecraft

### Inferences
- MakeCode Arcade plus TileCode is almost exactly the Kids Lab architecture: a web editor with a simulator, a tile and sprite asset editor, and a UF2 drag over USB to a handheld that runs a fixed engine or template. TileCode shows the "fixed engine + kid's rules" approach works on cheap hardware.
- Kodu's WHEN [sensor + filter] DO [verb + modifier] grammar, picked from icon tiles, is a proven template for a rule table that needs almost no reading.
- Bloxels' fixed colour meanings map well to a tile-grid game: a tile's colour or icon is its behaviour (wall, coin, hazard).

### Gaps
- I did not find a freely licensed screenshot of the MakeCode Arcade editor itself, Kodu, Bloxels, Tynker or Hopscotch on Wikimedia Commons. Official images: see the MakeCode hardware PNGs above. Adafruit Learn has tile map editor screenshots (e.g. https://learn.adafruit.com/makecode-arcade-platform-level/create-a-tilemap-level-in-makecode-arcade), but their licence was not checked.
- I could not open the official MakeCode docs on WebUSB / one-click download or Python (the URLs I tried returned 404). From general knowledge, but not verified here: MakeCode Arcade also has a Python editor, WebUSB download works only in Chromium-based browsers, and there is a debugger / slow-mo mode.
- I did not read the full text of the TileCode research paper, so its rule-editor UI details and child study results are not covered here.

## Which UI patterns reduce reading load?

### Takeaway
Fewer blocks, icon blocks, colour categories, toolboxes that open up in stages per level, and puzzle-sized tasks with built-in hints. A flat menu works up to about 10 commands. Past that, categories are needed and add cognitive load.

### Cited Findings
- Icon-only blocks plus a cut from 100+ to about 30 blocks made ScratchJr usable by pre-readers. Words were kept for readers. Source: [Flannery et al. 2013](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf).
- Block shapes that only fit where they are valid remove syntax errors. Source: [Portelance 2015](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/Portelance-2015-Constructing-ScratchJr.pdf).
- A flat block menu "is feasible only with a small set of commands (approximately up to 10)". Hierarchical menus allow more blocks but "can also increase cognitive load as the solver needs to remember the location of blocks". Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).
- Scaffold the blocks: start with a flat menu and few commands. Bring in parameters in steps: a fixed parameter, then a choice from a small set, then a free value. Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).
- Block limits can be hard (the UI blocks extra placements), soft (the puzzle is accepted with a "not optimal" note) or implicit (a canvas with no scrolling sets its own limit). Limits push kids toward loops and conditions. Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).
- MakeCode groups the toolbox into game-engine categories first and generic programming categories after. Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- Kodu rules are built only by picking tiles (sensor, filter, verb, modifier). Source: [Wikipedia: Kodu](https://en.wikipedia.org/wiki/Kodu_Game_Lab).
- Fixed colour meanings (red hazard, yellow coin, green terrain) let kids build levels with no text. Source: [Toy Insider](https://thetoyinsider.com/bloxels-review).
- Hints that change on each click (Tynker). Source: [Tynker guide](https://WWW.TYNKER.COM/hour-of-code/tynker-puzzle-teacher-guide.pdf). Research summary: high-level hints have longer-term effects, while detailed hints help more right away. Source: [hint research review (NJIT/Gidget, via NSF PAR)](https://par.nsf.gov//servlets/purl/10172568).

### Inferences
- For Kids Lab: per task, show 6–10 icon blocks in a flat strip, colour-coded by kind (movement, condition, score). Unlock more blocks as tasks progress rather than showing the full toolbox. A canvas that does not scroll (a fixed rule table) gives a natural implicit limit.

### Gaps
- No primary study found that measures reading load for kids aged 8–10 specifically.

## How do they show "what is running now"?

### Takeaway
I found little sourced evidence this round. The clearest pattern is a live simulator beside the code, and MakeCode keeps that simulator faithful to the hardware runtime.

### Cited Findings
- The MakeCode simulator runs the user's code and the game engine in an iframe whose JavaScript "corresponds directly to our C++ runtime". This keeps what kids see in the browser close to what runs on the device. Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- Puzzle platforms log events (attempt, edit, execution, reset, hint) per step. The paper recommends using that data to find the steps kids struggle with and add hints there. Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).

### Inferences
- Kids Lab could light up the rule row that just fired in the table, both in the preview and, if possible, on the handheld, to tie cause and effect together. This follows Kodu's rule-per-line structure.

### Gaps
- No source fetched on block highlighting or step mode in Code.org, Scratch or MakeCode. From general knowledge, Code.org highlights the running block and has a "Step" button, and MakeCode has a debugger / slow-mo. Neither was verified here (MakeCode debugging doc URL returned 404).

## What overloads kids?

### Takeaway
Too many blocks and menus, open-ended blank canvases with no examples, mismatched wording, and complex apps with little scaffolding.

### Cited Findings
- Scratch's 100+ text blocks and menus were judged too much for young children, which is why ScratchJr was built. Sources: [Flannery et al. 2013](https://sites.bc.edu/devtech/wp-content/uploads/sites/181/2018/02/scratchjr_idc_2013.pdf); [ScratchJr proposal](https://web.media.mit.edu/~mres/papers/ScratchJr-draft.pdf).
- Hopscotch: kids "may find the open options for creation intimidating and need to see some examples". Source: [Common Sense Media](https://www.commonsensemedia.org/app-reviews/hopscotch-hd).
- Tynker: "may be too overwhelming". Source: [Common Sense Media](https://www.commonsensemedia.org/website-reviews/tynker).
- Bloxels app: "learning curve a bit steep" because of minimal explanation. Source: [SLJ](https://www.schoollibraryjournal.com/story/kids-create-video-games-with-bloxels-no-coding-required-slj-review).
- Wording mismatch between a tutorial and a block name confuses beginners. Source: [SLJ on Hopscotch](https://www.schoollibraryjournal.com/story/hopscotch-app-introduces-kids-to-block-programming-slj-review).
- Hierarchical menus raise cognitive load. Source: [Pelánek & Effenberger 2020](https://www.fi.muni.cz/~xpelanek/publications/block-programming-puzzles.pdf).

### Inferences
- The current 3-column prototype (preview | build | tasks + mascot + toolbox) puts a lot on one screen. Keep the toolbox per task and small, and start from a working template game rather than a blank canvas, as Gamestar Mechanic did with play, then repair, then build.

### Gaps
- No quantitative study found on screen density for 8–10 year olds.

## How do they handle the jump from simulator to real device?

### Takeaway
MakeCode's model is a simulator that mirrors the runtime, then compile to UF2, then either drag the file to a USB drive the device exposes or pair once and download in one click. The friction points are bootloader mode, choosing the hardware, pairing, slow downloads on Chromebooks, and outdated bootloaders.

### Cited Findings
- The device's bootloader exposes a virtual USB drive, and copying the compiled binary onto it reprograms the device. Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).
- TileCode's kid-facing steps: device off, plug in, turn on so it enters file-copy mode with an on-screen indicator, copy the file to the "ARCADE" drive, the device reboots into the app. Source: [TileCode doc](https://microsoft.github.io/tilecode/doc/download).
- Pairing and choosing the hardware happen inside the Download flow. Sources: [MakeCode forum](https://forum.makecode.com/t/download-file/25603); [Adafruit](https://learn.adafruit.com/gone-fishing-game/load-a-makecode-game-on-pygamer-pybadge).
- Known pain points: 10–25 minute downloads on Chromebooks, failed downloads that need re-pairing, and bootloader updates before first use. Sources: [MakeCode forum](https://forum.makecode.com/t/download-file/25603); [Adafruit](https://learn.adafruit.com/makecode-arcade-pixel-art-sprites/update-the-pybadge-pygamer-bootloader).
- Simulator resolution matches the device (160×120 in Arcade). Source: [FDG'21](https://microsoft.com/en-us/research/uploads/prod/2021/06/fdg21-34.pdf).

### Inferences
- For Kids Lab (ESP32-S3, 800×480): render the preview at the device's exact aspect ratio and pixel grid. Since the handheld runs fixed templates, send only the rule table and level data (a small file) instead of flashing firmware, which avoids bootloader steps. Show clear on-device screens such as "ready to receive" and "got it".

### Gaps
- Official MakeCode WebUSB documentation could not be fetched (404), so browser support details are unverified.

## Right-to-left / Hebrew localization lessons

### Takeaway
Scratch and Blockly mirror the whole editor in RTL, but Scratch's Hebrew mode has reported bugs. Test mirrored layouts carefully, especially for movement directions and anything that drags.

### Cited Findings
- Scratch flips the whole interface for RTL languages. Source: [Scratch forum](https://scratch.mit.edu/discuss/post/5022278).
- A scratch-gui issue reports that in Hebrew, movement and coordinate blocks produce logic errors and the drag shadow is mirrored. Status unconfirmed. Source: [scratch-gui #10067 mirror](https://vat.pages.dev/scratchfoundation/scratch-gui/issues/10067).
- scratch-l10n has an `isRtl` locale helper. Source: [scratch-l10n README](https://app.unpkg.com/scratch-l10n@6.1.108/files/README.md).
- Blockly has an `rtl` option that lays out the UI and blocks right to left. Source: [Blockly docs](https://developers.google.com/blockly/reference/js/blockly.blocklyoptions_interface.rtl_propertysignature?hl=he).
- W3C Hebrew Gap Analysis covers Hebrew web text issues. Source: [W3C](https://www.w3.org/TR/hebr-gap/).

### Inferences
- In an RTL UI, arrows such as "right/left" can become ambiguous when mirrored. Game directions (the d-pad, a snake moving right) should not be mirrored, even when the panel order is. Using direction icons over words sidesteps part of the problem.

### Gaps
- No published study found on Hebrew-speaking children using block-based editors.
