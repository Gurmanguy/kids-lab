# How ML and AI are taught to children aged 8–12 (for Kids Lab)

Research date: 2026-12-02. Scope: tools and curricula, imitation learning ("train from your own play"), reinforcement learning for kids, misconceptions, generative AI and under-13 rules, and tiny offline models for an ESP32-S3 handheld. Unless a finding says it was checked against a full page, it comes from search snippets. Two pages blocked automated fetching: the ML for Kids worksheets page renders client-side, and its PDFs on S3 returned 403.

## 1. Tools and curricula: what the kid does, ages, concept taught

### Takeaway
Almost every mainstream kids' ML tool uses the same loop: **collect labelled examples → train → test on new input → spot errors and bias → use the model in a program you build (Scratch or MakeCode)**. Two tools are especially close to Kids Lab. Machine Learning for Kids already has a Scratch Pac-Man that learns from the kid's own play, and micro:bit CreateAI already trains on a laptop and runs the model offline on a microcontroller.

### Cited Findings
**AI4K12 Five Big Ideas** (a framework, not a tool)
- The five ideas are: 1 Perception, 2 Representation & Reasoning, 3 Learning, 4 Natural Interaction, 5 Societal Impact. Grade-band progression charts exist for K-2, 3-5, 6-8 and 9-12 — [AI4K12](https://ai4k12.org/); [Grade band charts](https://ai4k12.org/gradeband-progression-charts/)
- Images: the poster is a PDF at https://ai4k12.org/wp-content/uploads/AI4K12_Five_Big_Ideas_Poster_v2.pdf and the wheel graphic is a PNG at https://ai4k12.org/wp-content/uploads/2020/07/5BigIdeasWheel.png — [AI4K12](https://ai4k12.org/)
- Kids Lab mapping (inference): hand-written snake rules fit Big Idea 2 (Representation & Reasoning). The snake learned from play fits Big Idea 3 (Learning). Comparing the two touches Big Idea 5.

**Machine Learning for Kids** (Dale Lane, built on IBM Watson; GitHub repo `IBM/taxinomitis-docs`)
- Its worksheets include game projects: **Pac-Man, Noughts and Crosses** (also in event and Python versions), **Rock Paper Scissors, Catch the Ball, Golf, Hoops, Quiz Show and Top Trumps** — [worksheet PDF list on GitHub](https://github.com/IBM/taxinomitis-docs/tree/master/project-worksheets/pdf); [Top Trumps worksheet](https://hmwebassets.s3.amazonaws.com/mfk/27/worksheet-toptrumps.pdf)
- No Snake worksheet appears in the visible part of the list — [GitHub list](https://github.com/IBM/taxinomitis-docs/tree/master/project-worksheets/pdf)
- Details of the Pac-Man and Noughts and Crosses projects are under section 2.

**Code.org (now rebranding as CodeAI)**
- **AI for Oceans** is listed for Grades 3+ in 25+ languages. Students pick their own labels for randomly generated fish images, and the labelled data trains a model that then labels new fish by itself. The companion videos are "AI: Machine Learning", "AI: Training Data & Bias" and "AI: Impact on Society" — [code.org/oceans](https://code.org/oceans); [Lesson plan, CS Fundamentals Course F](https://curriculum.code.org/csf-20/coursef/12/); [Hour of Code lesson](https://curriculum.code.org/hoc/plugged/9/)
- The bias lesson teaches that bias often comes from the type or source of the data, and that **more data does not automatically remove bias** — [CS Principles Unit 9 Lesson 6](https://curriculum.code.org/csp-20/unit9/6/); [CS Discoveries Lesson 15 (2024)](https://studio.code.org/s/csd5-2024/lessons/15)
- Code.org lists elementary AI curricula for grades 3-5, and the newer **AI Discoveries and AI Foundations** courses complete a K–12 pathway — [code.org/ai](https://code.org/ai); [CodeAI launch](https://code.org/codeai-launches-ai-foundations-and-ai-discoveries)
- **Exploring Generative AI** targets grades 8–12 (launched Feb 2025 with Amazon). Code.org's **AI Tutor requires students to be 13+** — [Exploring Generative AI](https://code.org/curriculum/generative-ai); [SD Times](https://sdtimes.com/ai/code-org-and-amazon-launch-new-curriculum-to-teach-ai-skills-to-kids-in-grades-8-12/); [AI Tutor FAQ](https://support.code.org/hc/en-us/articles/40542019587213-AI-Tutor-FAQ)
- I could not confirm a "How AI Works" video series in the search results. The named videos are the three listed above.

**MIT RAISE / Day of AI**
- The 3-5 track (2022-era materials) was about 4 hours of online and unplugged activities in 30–60 minute blocks, themed on machine learning and bias. It is a spiral curriculum aligned with the UNESCO AI Competency Framework, free under CC-BY-SA — [Day of AI curriculum overview](https://raise.mit.edu/resources/curricula/day-of-ai/); [MIT Open Learning](https://openlearning.mit.edu/news/day-ai-teaches-k-12-students-about-artificial-intelligence-mit-way); [2024 impact report PDF](https://raise.mit.edu/wp-content/uploads/2025/03/2024-Day-of-AI-Impact-Report.pdf)
- Example activities at launch: a face-recognition app, a recommendation system, AI art, GANs and deepfakes, and algorithmic bias — [MIT News 2022](https://news.mit.edu/index%2Ephp/2022/day-ai-brings-digital-literacy-classrooms-0601)

**Cognimates** (Stefania Druga, MIT Media Lab)
- Open-source AI literacy on top of Scratch, for ages 7–14 (one project page says 7–10 with parents). Kids train their own models and build a **Rock Paper Scissors game that gets better at playing against them over time**. It can also program hardware — [MIT Media Lab post](https://www.media.mit.edu/posts/kids-teach-ai-a-little-humanity-with-cognimates/); [Project page](https://www.media.mit.edu/projects/cognimates/overview/)
- **Scratch Copilot** (2025) is an AI assistant inside Cognimates for ages 7–12. It helps with ideas, code, debugging and assets. The study found better creative self-efficacy but warned of **over-reliance** — [par.nsf.gov paper](https://par.nsf.gov/servlets/purl/10638838); [Warwick summary](https://warwick.ac.uk/fac/cross_fac/eduport/edufund/projects/yang/projects/scratch-copilot-supporting-youth-creative-coding-with-ai/)

**Experience AI** (Raspberry Pi Foundation and Google DeepMind)
- Free lesson plans, slides, worksheets and videos, mainly for secondary school — [experience-ai.org](https://experience-ai.org/en/)
- The Foundation's **Discovering AI** lessons have a version for ages 8–12 and one for 13–16. Its AI literacy projects use image and voice recognition, and **generative AI is reserved for learners aged 13 and over** — [Raspberry Pi blog](https://www.raspberrypi.org/blog/ai-education-resources-ai-awareness-day/)

**Google Teachable Machine** (teachablemachine.withgoogle.com)
- Trains image, sound or pose models in the browser with no code. Training and classification can run on the user's own machine, so data does not have to go to a server — [Google codelab](https://codelabs.developers.google.com/codelabs/tensorflowjs-teachablemachine-codelab); [Hackster](https://hackster.io/news/google-s-teachable-machine-uses-tensorflow-js-to-bring-code-free-machine-learning-to-the-browser-53ffcdec0099)
- It exports **TensorFlow Lite for Microcontrollers**: an Arduino sketch with the model preloaded. Image projects must use the "Embedded model" option — [Teachable Machine community guide](https://github.com/googlecreativelab/teachablemachine-community/blob/master/snippets/markdown/tiny_image/GettingStarted.md)

**micro:bit CreateAI and MakeCode ML** (the closest analogue to Kids Lab)
- Students collect their own accelerometer data (clap, wave, jump), then train, test and improve a model and use it in MakeCode. **The model runs on the micro:bit V2 itself.** Any micro:bit can collect data and train, but running the model needs the V2 — [CreateAI user guide](https://microbit.org/get-started/user-guide/microbit-createai/); [CreateAI page](https://microbit.org/createai/); [Launch news, Nov 2024](https://microbit.org/news/2024-11-20/microbit-CreateAI-launch)
- There is a 7–8 lesson unit in which students build an exercise timer, with a lesson on bias from gaps in training data — [Developing AI literacy with the micro:bit](https://microbit.org/teach/lessons/developing-ai-literacy-with-the-microbit/); [Evaluating data lesson](https://microbit.org/teach/lessons/exploring-ml-evaluating-data/); [First lessons](https://microbit.org/teach/lessons/first-lessons-with-microbit-createai/)

### Inferences
- CreateAI's "train on laptop, run offline on the device" flow is a proven classroom pattern for exactly the Kids Lab handheld. Its lesson sequence (collect, train, test, improve, code with the model, discuss bias) is a ready template.
- All of these curricula put **bias and data quality** front and centre. Kids Lab can do this naturally: "my snake only learned what I did. I never went near walls, so it doesn't know walls."

### Gaps
- I could not fetch the current Day of AI lesson list for grades 3-5 (dayofai.org/curriculum), so its 2025–26 lesson titles are unconfirmed.
- I found no specific "Scratch ML extension" beyond ML for Kids and Cognimates. RAISE's App Inventor and PIC (Personal Image Classifier) tools were not checked.
- Image URLs: only the AI4K12 graphics were confirmed. Experience AI images are relative paths (for example `/assets/pages/home_page/teach-….png` on experience-ai.org). The Teachable Machine, AI for Oceans and CreateAI screenshot URLs were not retrieved.

## 2. "Train an agent from your own play" (imitation learning) for kids

### Takeaway
There is a direct precedent. **ML for Kids "Pac-Man"** has kids play a Scratch Pac-Man, record their moves, and train a **decision tree** so Pac-Man learns to avoid the ghost. **Noughts and Crosses** and Cognimates **Rock Paper Scissors** do the same for turn-based games. The Kids Lab snake idea is the same activity on a grid game, with a microcontroller twist.

### Cited Findings
- In ML for Kids Pac-Man, students play several games in a Scratch template, save a training version, and the model is "trained based on how they play". The labels are the moves (up, down, left, right, no diagonals). The topic is **decision tree learning**. Students then watch whether the trained Pac-Man avoids the ghost — [Teacher's notes PDF](https://hmwebassets.s3.amazonaws.com/mfk/12/teachersnotes-pacman.pdf); [Worksheet PDF](https://hmwebassets.s3.amazonaws.com/mfk/12/worksheet-pacman.pdf) (both from search snippets; direct fetch returned 403)
- The teacher's notes say the screenshots are from Scratch 2, and Scratch 3 navigation may be harder — [Teacher's notes](https://hmwebassets.s3.amazonaws.com/mfk/12/teachersnotes-pacman.pdf)
- There is a Noughts and Crosses worksheet, plus event and Python variants — [Worksheet](https://hmwebassets.s3.amazonaws.com/mfk/26/worksheet-noughtsandcrosses.pdf); [GitHub list](https://github.com/IBM/taxinomitis-docs/tree/master/project-worksheets/pdf)
- Cognimates Rock Paper Scissors "gets better at playing … with them over time" — [MIT Media Lab](https://www.media.mit.edu/posts/kids-teach-ai-a-little-humanity-with-cognimates/)

### Inferences
- **Snake "situation → move" table.** Features could be food direction (up, down, left, right as a sign of dx and dy) and danger in each of the three relative directions (3 bits). Together with the current heading, that gives roughly 4 × 8 × 4 = 128 states. That is small enough for an exact **lookup table** (state → majority move from the kid's play), and kids can read it, edit it, and see empty cells for "situations I never showed it". Nearest-neighbour can fill the empty cells. This is my design suggestion, not sourced.
- Pac-Man is proof that kids can grasp "it copies what I did, including my mistakes". A good comparison activity: play badly on purpose, retrain, and watch the snake inherit your bad habits.

### Gaps
- I could not read the full Pac-Man and Noughts and Crosses worksheet text, so the exact feature encoding (coordinates or relative positions) is unconfirmed. The worksheets also have no explicit age label.
- I found no published Snake imitation-learning activity for kids.

## 3. Reinforcement learning for kids (unplugged and digital)

### Takeaway
MENACE (matchboxes and beads), Hexapawn and "be the agent" physical games are classic, well-documented ways to teach reward and trial and error. Programs for ages 5–13 exist, which suggests 8–12 year olds can follow the idea when it is physical and visible. I found no controlled studies on how well they understand it.

### Cited Findings
- **MENACE** (Donald Michie): one matchbox per board position, coloured beads for moves. Winning moves get extra beads, losing moves lose beads, and play starts random — [Wikipedia](https://en.wikipedia.org/wiki/Matchbox_Educable_Noughts_and_Crosses_Engine); [UMass lecture slides](https://people.cs.umass.edu/~pthomas/courses/COMPSCI_389_Fall2025/28%20MENACE.pdf)
- Primary-school use: students at Whitchurch Highlands PS (YRDSB, Canada) trained a bead-based tic-tac-toe machine to see "how reinforcement training can allow a computer to learn" — [YRDSB news](https://www2.yrdsb.ca/node/4666)
- **Hexapawn**: a smaller board game for the same matchbox learning, with a ready kit (note small parts) — [UW–Madison MRSEC](https://education.mrsec.wisc.edu/hexapawn/); [Manchester teachers' resource](https://personalpages.manchester.ac.uk/staff/Andrew.Hazel/teachers_resources/hexapawn/hexapawn.html)
- **Treasure Hunt on a Desert Island** (Oxford): an RL game designed for children aged 5–13 — [Oxford MPLS](https://www.mpls.ox.ac.uk/public-engagement/latest/treasure-hunt-on-a-desert-island-a-fun-way-to-learn-reinforcement-learning)
- **Learn Like a Computer** (Canada Learning Code): unplugged, grades 1–8. Trial and error is framed as "computers' favourite method". In a guessing game, hints act as the reward — [Lesson](https://canadalearningcode.ca/lessons/learn-like-a-computer); [PDF](https://www.canadalearningcode.ca/wp-content/uploads/CLC-Week-Learn-like-a-computer.pdf)
- A SIGCSE 2023 physical activity has students act as the RL agent — [par.nsf.gov](https://par.nsf.gov/servlets/purl/10482686)
- AI Unplugged (German collection of unplugged AI activities) — [PDF](https://computingeducation.de/aiunplugged-en.pdf); The Tech Interactive's Machine Learning Unplugged — [lesson](https://thetech.org/education/education-resources/lessons/machine-learning-unplugged)

### Inferences
- A natural third stage for Kids Lab: "**matchbox snake**". Each table cell holds counts or "beads" per move. When the snake eats, the moves in that episode gain beads; when it dies, the last move loses beads. This is the same table data structure as imitation learning, so it ships to the ESP32 the same way. Kids can run it physically with cups and tokens first.
- Done as a lookup table, all three methods (rules, imitation, RL) produce an artefact the kid can inspect and compare.

### Gaps
- I found no rigorous study measuring how well 8–12 year olds understand reward and credit assignment. The evidence is activity reports, not learning-outcome data.

## 4. Children's misconceptions about AI and what helps

### Takeaway
Children often see AI as human-like ("has feelings"), as smarter than themselves, or as having "pre-installed intelligence" rather than learning from data. The research suggests starting from children's existing ideas, using precise language, and letting them build and train systems themselves. Controlled evidence for specific fixes is thin.

### Cited Findings
- Druga et al. (IDC 2017, ages 4–10, 27 children): older children (6–10) tended to rate agents as **more intelligent than themselves**; younger children were less sure — [MIT Media Lab](https://www-prod.media.mit.edu/publications/hey-google-is-it-ok-if-i-eat-you-initial-explorations-in-child-agent-interaction/); [MIT Media Lab post](https://www.media.mit.edu/posts/kids-ai-devices/)
- Druga, Williams, Park and Breazeal (IDC 2018) found developmental differences in how children attribute intelligence and social-emotional traits to smart toys — [MIT Media Lab](https://www-prod.media.mit.edu/publications/how-smart-are-the-smart-toys-children-s-and-parents-attributions-of-intelligence-to-computational-objects-idc-2018)
- Finnish 5th and 6th graders: three misconception types — **non-technological AI, anthropomorphic AI, and AI as a machine with pre-installed intelligence**. Most were shallow. The authors recommend clear, context-specific language, since wording itself feeds misconceptions — [Mertala, Fagerlund & Calderon 2022](https://jyx.jyu.fi/bitstreams/8c479b20-e548-409b-9a22-c2fd899e660f/download); [arXiv](https://arxiv.org/abs/2311.16644v1)
- Scottish children aged 6–11 with smart speakers mostly overestimated their intelligence and were unsure whether they had feelings or agency ("Alexa doesn't have that many feelings") — [Andries & Robertson](https://arxiv.org/abs/2305.05597)
- In Cyprus (233 primary students), perceptions varied by gender, grade and prior digital-skills training. The authors say teaching should build on existing perceptions — [Kasinidou & Kleanthous, AAAI 2026](https://ojs.aaai.org/index.php/AAAI/article/view/41507)
- In a 2026 study, children aged 6–11 approached AI toys with curiosity and treated them as social beings — [arXiv 2604.02629](https://arxiv.org/html/2604.02629v1); [UW news 2026](https://www.washington.edu/news/2026/09/02/how-kids-play-with-ai-toys/)

### Inferences
- The "pre-installed intelligence" misconception is exactly what a **rules versus learned snake** comparison attacks. The kid sees that one brain was written by them and the other came from their own examples, and that both are just a table on the handheld. Showing the table directly ("this is the whole brain") is a strong demystifier.
- Language tip for course copy: avoid saying the snake "thinks" or "wants". Say "looks up" or "picks the move it saw most".

### Gaps
- I found no controlled intervention study showing which lesson design reduces anthropomorphism best. The evidence is descriptive.
- I did not locate Touretzky- or Williams-authored misconception papers (for example PopBots) in this pass.

## 5. Generative AI with under-13s: terms, privacy, recommendations

### Takeaway
Leading curricula keep **hands-on generative AI for 13+**: Raspberry Pi's AI literacy projects and Code.org's AI Tutor. For 8–12 they teach about generative AI rather than having kids use chatbots directly. Consumer chatbot terms are 13+ (ChatGPT, with parental consent for teens) or 18+ (Claude.ai). Gemini allows under-13 access only through a parent-managed Family Link account.

### Cited Findings
- Raspberry Pi AI literacy projects are hands-on with image and voice recognition, and **generative AI only for learners 13+** — [Raspberry Pi blog](https://www.raspberrypi.org/blog/ai-education-resources-ai-awareness-day/)
- The Raspberry Pi teacher guide recommends an acceptable-use policy covering e-safety, privacy and security, plus transparency about using generative tools — [Raspberry Pi blog](https://www.raspberrypi.org/blog/new-guide-on-using-generative-ai-for-teachers-and-schools/). Its draft principles for safe edtech are at [this PDF (2026)](https://www.raspberrypi.org/app/uploads/2026/07/Draft_principles_for_safe_and_responsible_edtech.pdf)
- Raspberry Pi's approach is "think first, prompt second" — [Raspberry Pi blog](https://www.raspberrypi.org/blog/encouraging-learners-to-think-first-prompt-second/)
- A Computing at School author says under-13s cannot legally use online generative AI services, except Gemini via a family account. This is opinion and was not verified as law — [CAS 2025](https://www.computingatschool.org.uk/forum-news-blogs/2025/july/interactive-and-safe-ai-for-ks2-upwards/)
- Code.org AI Tutor is 13+, and Exploring Generative AI is for grades 8–12 — [AI Tutor FAQ](https://support.code.org/hc/en-us/articles/40542019587213-AI-Tutor-FAQ); [Exploring Generative AI](https://code.org/curriculum/generative-ai)
- OpenAI requires users to be 13+ with parental consent under 18, has an Under-18 API guidance page for developers, and is rolling out age prediction — [OpenAI Under-18 API guidance](https://developers.openai.com/api/docs/guides/safety-checks/under-18-api-guidance); [OpenAI age prediction](https://openai.com/index/building-towards-age-prediction/)
- Gemini: under-13 access through Family Link, own account at 13–17. Claude.ai: 18+ — [tech-insider comparison (secondary)](https://tech-insider.org/character-ai-vs-chatgpt-vs-claude-age-verification-2026/); [arXiv chatbot age-gating study](https://arxiv.org/html/2602.10251v1)
- Cognimates Scratch Copilot (ages 7–12) shows a researcher-built, guarded assistant for asset creation and debugging can work, but it flags over-reliance — [par.nsf.gov](https://par.nsf.gov/servlets/purl/10638838)

### Inferences
- Safe options for Kids Lab: (a) **teacher-operated** generation, where the class writes a prompt together and the adult runs it, for example for sprite or tile ideas; (b) a **server-side, filtered, no-account** asset generator with no free chat and no personal data stored; (c) unplugged "prompt crafting" exercises, where kids write a description and a partner draws it. Avoid direct child accounts on consumer LLMs.
- COPPA (US) requires verifiable parental consent before collecting personal information from under-13s, so any recorded kid data (including gameplay logs) should stay local or be anonymous. This is general knowledge, and I did not fetch an FTC source in this pass.

### Gaps
- I did not fetch primary sources for the provider terms (OpenAI, Google, Anthropic ToS pages) or for COPPA (ftc.gov). Verify before publishing.
- I found no Day of AI statement on generative AI tools for grades 3–5.

## 6. Tiny models that run offline on a microcontroller

### Takeaway
Decision trees, lookup tables and k-NN on a few features fit easily on an ESP32-S3. Existing tools export scikit-learn models to plain C, and kids' products (micro:bit CreateAI, Teachable Machine TF Lite Micro) already ship laptop-trained models to microcontrollers.

### Cited Findings
- **micromlgen** ports decision trees, random forests, XGBoost, Gaussian Naive Bayes, SVM and PCA to plain C. k-NN is not supported — [GitHub](https://github.com/eloquentarduino/micromlgen); [Eloquent Arduino blog](https://eloquentarduino.github.io/2020/10/decision-tree-random-forest-and-xgboost-on-arduino)
- The usual approach is to hard-code the decision tree splits as if/else statements. ESP32-class boards have about 1 MB of flash, enough for tens of thousands of splits — [Eloquent Arduino](https://eloquentarduino.github.io/2020/10/decision-tree-random-forest-and-xgboost-on-arduino)
- **emlearn** is an embedded ML exporter (C, MicroPython), presented at FOSDEM 2025 as milliwatt-scale ML — [GitHub](https://WWW.GITHUB.COM/emlearn/emlearn); [emlearn-micropython](https://github.com/emlearn/emlearn-micropython); [FOSDEM 2025 slides](https://fosdem.org/2025/events/attachments/fosdem-2025-4524-milliwatt-sized-machine-learning-on-microcontrollers-with-emlearn/slides/237751/FOSDEM_20_zDTNPqa.pdf)
- **sklearn2c** supports a k-NN classifier — [GitHub](https://github.com/EmbeddedML/sklearn2c). There is also a hand-written C++ k-NN for ESP32 — [GitHub](https://github.com/joaocarvalhoopen/KNN__K_Nearest_Neighbors_in_C_Plus_Plus)
- Teachable Machine exports TF Lite Micro for Arduino, and micro:bit CreateAI runs on the micro:bit V2 — [TM guide](https://github.com/googlecreativelab/teachablemachine-community/blob/master/snippets/markdown/tiny_image/GettingStarted.md); [CreateAI guide](https://microbit.org/get-started/user-guide/microbit-createai/)

### Inferences
- For Kids Lab, no library is really needed. A **lookup table** (about 128 states → move, 1 byte each) or a **k-NN over a few hundred recorded (state, move) rows** can be serialised as JSON or binary from the laptop and interpreted by the game runtime on the ESP32-S3. A **depth-3 to 4 decision tree** is a third option kids can draw as a flowchart and compare to their hand-written rules, which are themselves a hand-made decision tree. All three are kid-inspectable, unlike a neural network.
- Teaching sequence suggestion: rules (a decision tree I wrote) → imitation (table or k-NN from my play) → RL ("matchbox" bead counts updated by reward) → compare the three in a snake tournament on the handheld.

### Gaps
- I found no published kids' curriculum that exports a model to an ESP32 specifically. The micro:bit is the closest.
