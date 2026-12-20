# The Hadal Project — Development Roadmap

**Document status:** Revised initial development plan  
**Engine:** Unreal Engine 5  
**Primary language:** C++  
**Development style:** Incremental milestones, small commits and manual in-game verification  
**Development priority:** Submarine first; world and horror content later

---

## 1. How to Use This Roadmap

Work on one milestone at a time.

For each milestone:

1. Inspect the existing project and relevant code before making changes.
2. Summarise the proposed implementation and identify any assumptions.
3. Implement only the current milestone and its necessary supporting work.
4. Compile the project and resolve errors introduced by the changes.
5. Run relevant automated tests where practical.
6. Provide clear manual testing steps for the developer to perform in Unreal Editor.
7. Do not claim that an in-editor test has passed unless it was actually performed.
8. Summarise changed files, known limitations and any follow-up work.
9. Suggest a concise Git commit message.
10. Wait for the developer to confirm the milestone is accepted before starting the next one.

Do not silently skip milestones or implement future features early.

## 2. Development Rules

### Scope control
- Implement the smallest complete version of the current milestone.
- Avoid unrelated refactors and speculative framework work.
- Do not add placeholder gameplay systems that belong to later milestones.
- Keep the project buildable at the end of each milestone.
- If a requirement is unclear or conflicts with the current project, explain the issue before making a significant architectural decision.
- Do not build the surrounding underwater world while the submarine-first phases are in progress.
- A simple test space is allowed only as a practical environment for testing the submarine. It is not a world-building milestone.

### Code quality
- Follow the conventions already used in the project.
- Prefer clear, understandable C++ over premature abstraction.
- Use Unreal Engine systems and patterns appropriately.
- Avoid unnecessary dependencies and paid services.
- Keep comments useful and limited.
- Do not overwrite or remove existing work without explaining why.

### Testing
- Distinguish between compilation, automated tests and manual gameplay tests.
- Provide exact steps to reproduce and verify each feature.
- Include edge cases where relevant.
- If Unreal Editor interaction is required, provide the developer with the steps rather than claiming to have performed them.

### Git
- Keep commits small and related to the completed milestone.
- Use realistic commit messages describing the actual change.
- Do not commit generated build products, intermediate files or other files excluded by the project's Git configuration.
- Do not amend, reset or rewrite existing commits unless explicitly asked.
- Commit after a milestone has been tested and accepted, not merely because code has been generated.

## 3. Project Setup and Architecture

Use a separate Unreal project and Git repository from Roadside.

Suggested high-level organisation (adapt to Unreal's generated project structure):

```text
TheHadalProject/
├── TheHadalProject.uproject
├── Source/
├── Content/
├── Config/
├── Docs/
│   ├── Game_Concept.md
│   ├── Development_Roadmap.md
│   └── Development_Log.md
├── README.md
└── .gitignore
```

Potential gameplay responsibilities, to be introduced only as needed:

| Area | Responsibility |
|---|---|
| Submarine | Vehicle body, movement, propulsion and depth |
| Submarine Components | Rudder, propulsor, ballast or other components as required |
| Player | First-person movement and interaction inside the vessel |
| Interaction | Interacting with stations, doors and equipment |
| Navigation | Steering and navigation controls |
| Sonar | Detecting and tracking contacts |
| Cameras | External camera feeds |
| Systems | Power, pressure and mechanical condition |
| AI | Submarine AI behaviour and dialogue |
| Narrative | Evidence, objectives and progression |
| Horror | Scripted and systemic psychological events |

This is a conceptual breakdown, not a requirement to create every class at project setup. Avoid building empty systems in advance.

---

# Phase 1 — Submarine Foundation

**Goal:** Establish the submarine as a controllable vehicle before developing its interior or the surrounding game world.

The initial prototype should use simple placeholder geometry and a plain test environment. Do not spend time creating a finished submarine model, underwater scenery or horror atmosphere at this stage.

## Milestone 1 — Project and Development Baseline

Tasks:
- Confirm the fresh Unreal Engine C++ project opens and builds.
- Confirm the project uses its own Git repository, separate from Roadside.
- Confirm `.gitignore` excludes generated Unreal and IDE files.
- Confirm Git LFS tracking for relevant Unreal binary assets.
- Add the project documentation under `Docs/`.
- Inspect the generated template and identify reusable components.
- Confirm the Codex, Visual Studio and Unreal Editor workflow.

Acceptance criteria:
- The project opens in Unreal Editor.
- The C++ project builds successfully.
- Git tracks source, project configuration and documentation without generated build folders.
- The existing template setup is understood.
- No submarine gameplay is added as part of this setup milestone.

## Milestone 2 — Submarine Actor and Physical Prototype

Tasks:
- Plan the simplest suitable C++ submarine actor.
- Establish a root component and a basic visible hull placeholder.
- Establish collision appropriate for a first movement prototype.
- Place the submarine in a plain test map.
- Confirm the actor can be possessed or otherwise controlled using a deliberately simple temporary setup, if required for testing.
- Keep the actor and its responsibilities straightforward; do not create empty systems for future features.

Acceptance criteria:
- A submarine actor exists in the level.
- Its placeholder hull and collision behave as expected.
- The actor can be inspected and tested independently of a finished interior or world.
- The project builds and the test map runs.

## Milestone 3 — Basic Submarine Movement

Tasks:
- Implement forward and reverse movement.
- Implement turning.
- Implement vertical movement for diving and surfacing.
- Add adjustable throttle or speed input.
- Keep movement parameters configurable for testing.
- Use a simple, stable movement approach rather than attempting full hydrodynamic simulation.

Acceptance criteria:
- The submarine responds consistently to movement input.
- Forward, reverse, turning and vertical movement can be tested independently.
- The submarine remains controllable and stable.
- The controls are understandable and suitable for further tuning.

## Milestone 4 — Movement Feel and Handling

Tasks:
- Introduce gradual acceleration and deceleration.
- Tune turning response.
- Tune vertical movement response.
- Introduce a deliberate sense of mass and inertia.
- Ensure releasing input does not produce abrupt or unintuitive behaviour.
- Test movement at different speeds and during combined manoeuvres.

Acceptance criteria:
- The submarine feels heavier and more deliberate than a character or small aircraft.
- Acceleration, stopping, turning and vertical movement are predictable.
- Handling can be tuned without rewriting the movement implementation.
- No attempt is made to simulate every real-world hydrodynamic effect prematurely.

## Milestone 5 — Basic Navigation Feedback

Tasks:
- Add the minimum debug or temporary feedback needed to test heading, speed and depth.
- Keep this feedback functional and simple; do not build a polished cockpit UI.
- Make it possible to verify that movement inputs produce the expected results.
- Document current movement assumptions and limitations.

Acceptance criteria:
- Heading, speed and depth can be inspected during testing.
- Feedback updates correctly as the submarine moves.
- The feedback is sufficient to tune and verify the vehicle.

### Phase 1 Gate

Do not move on until the submarine can move forward and backward, turn, dive and surface reliably, with handling that feels deliberate and can be tuned. The vehicle should be testable in a plain environment without needing a finished interior or underwater world.

---

# Phase 2 — Submarine Structure and Interior

**Goal:** Develop the submarine's physical layout around the established vehicle, then allow the player to move around inside it.

## Milestone 6 — Submarine Exterior and Component Layout

Tasks:
- Establish the intended broad exterior shape and proportions.
- Decide how the hull, propulsion and steering components will be represented.
- Replace or improve placeholder geometry only to the extent needed for the current stage.
- Keep the model generic and original rather than copying a real submarine design.
- Ensure the exterior model remains compatible with the existing movement and collision setup.

Acceptance criteria:
- The submarine has a coherent exterior form.
- Its visible components are positioned consistently with their intended function.
- Existing movement still works after the model update.
- Visual polish is not allowed to derail functional development.

## Milestone 7 — Interior Blockout

Tasks:
- Establish a basic interior layout that fits the submarine concept.
- Block out only the spaces needed to test scale and movement.
- Plan the cockpit/navigation, sonar, communications, machinery and other intended areas without building all their functionality.
- Check doorways, corridors, stairs or ladders if needed, and usable floor space.
- Keep the blockout simple and easy to change.

Acceptance criteria:
- The interior layout is navigable in principle.
- Scale and circulation can be assessed.
- The layout supports the intended walk-around interaction model.
- No surrounding ocean environment or story locations are required.

## Milestone 8 — First-Person Player Movement Inside the Submarine

Tasks:
- Establish the player starting position inside the submarine.
- Implement or adapt first-person movement.
- Add mouse look and appropriate movement controls.
- Check collision, camera height and movement through the blockout.
- Keep the player controller separate from vehicle movement responsibilities.

Acceptance criteria:
- The player can walk around the interior blockout.
- The player can look around and move without getting stuck in normal routes.
- The player and submarine movement responsibilities do not interfere with each other.

## Milestone 9 — Basic Interaction Foundation

Tasks:
- Establish a straightforward interaction approach.
- Add interaction targeting and a simple prompt.
- Support a basic test object or control.
- Handle out-of-range and unavailable interactions.
- Keep interaction logic separate from individual object behaviour where practical.

Acceptance criteria:
- The player can identify and interact with a test object.
- Prompts update predictably.
- Interaction does not trigger through walls or outside the intended range.
- The system is small enough to extend to stations and doors later.

### Phase 2 Gate

The submarine should have a usable exterior and a basic walkable interior. The player can move around inside it, and the project has a simple, tested foundation for physical interactions.

---

# Phase 3 — Submarine Controls and Onboard Systems

**Goal:** Make the submarine operable from its intended interior stations and establish its essential onboard functionality.

## Milestone 10 — Navigation Control Station

Tasks:
- Add a basic navigation station in the interior.
- Allow the player to take control of the submarine at the station.
- Route propulsion, steering and vertical movement inputs to the submarine.
- Allow the player to leave the station safely.
- Prevent control from remaining active unintentionally after leaving.

Acceptance criteria:
- The player can walk to the station and take control.
- The submarine responds to station input.
- The player can leave the station and regain normal movement.
- Vehicle input is not unintentionally retained.

## Milestone 11 — Basic Instruments and Displays

Tasks:
- Add basic speed, heading and depth displays.
- Present the information in a simple readable form.
- Ensure displays reflect the submarine's actual state.
- Avoid designing a complete polished cockpit interface at this stage.

Acceptance criteria:
- Instrument readings update correctly.
- The player can understand the submarine's basic operating state.
- Displays do not become disconnected or contradictory to the vehicle simulation.

## Milestone 12 — Basic Power and Mechanical Systems

Tasks:
- Establish a simple representation of power availability.
- Identify which basic submarine functions depend on power.
- Add a basic mechanical condition value only if it supports later gameplay.
- Keep the first implementation deterministic and easy to test.
- Do not add repair busywork, crafting or resource collection.

Acceptance criteria:
- The basic power/mechanical model behaves predictably.
- Any effects on vehicle functionality are clear.
- The systems remain limited and do not distract from operating the submarine.

## Milestone 13 — Depth, Pressure and Safety Limits

Tasks:
- Establish a reliable depth value and display.
- Define a provisional pressure model or depth limit suitable for gameplay.
- Provide clear feedback as the submarine approaches a limit.
- Keep the implementation simple until the intended gameplay need is clearer.

Acceptance criteria:
- Depth changes are consistent and readable.
- Pressure or depth limitations behave predictably.
- The system can be extended later without requiring a complete rewrite.

## Milestone 14 — Core Submarine Functionality Review

Tasks:
- Review the vehicle movement, handling, control station and instruments together.
- Test normal operation and edge cases.
- Identify major usability and technical issues.
- Fix issues within the existing scope.
- Record limitations and decisions before adding more systems.

Acceptance criteria:
- The submarine can be operated through its intended basic controls.
- Movement and instruments work together consistently.
- The player can enter and leave the control station safely.
- The core vehicle experience is stable enough to support additional onboard systems.

### Phase 3 Gate

The submarine must be a functioning, controllable vehicle with a basic walkable interior, a working navigation station and understandable instruments. Do not begin world building or horror content yet.

---

# Phase 4 — Additional Submarine Systems and Polish

**Goal:** Complete and refine the submarine as a self-contained playable vehicle and interior.

## Milestone 15 — Sonar System

Tasks:
- Create a basic sonar display.
- Detect configured test objects within a defined range.
- Display contact direction and approximate distance.
- Distinguish contacts from background noise.
- Start with reliable, deterministic contacts; do not add supernatural behaviour.

Acceptance criteria:
- Test objects produce sonar contacts.
- Contact direction and distance are understandable.
- Contacts disappear or update appropriately when out of range.
- The system can later be used to support exploration.

## Milestone 16 — External Camera System

Tasks:
- Add one or more external camera viewpoints.
- Allow the player to switch camera feeds at a station.
- Display a basic camera label or identifier.
- Provide a clear way to return to the normal station view.
- Use test geometry as needed; do not build the finished world for this milestone.

Acceptance criteria:
- The player can switch between available feeds.
- Camera views show the correct test scene.
- Returning to the normal view works consistently.

## Milestone 17 — Doors, Hatches and Compartment Access

Tasks:
- Add a small number of representative doors or hatches.
- Support opening and closing through physical interaction.
- Add appropriate collision and basic animation where practical.
- Consider access between compartments without building every room in detail.

Acceptance criteria:
- Doors and hatches respond reliably to interaction.
- Collision and movement behave correctly during opening and closing.
- The implementation can be reused for other submarine access points.

## Milestone 18 — Lighting and Basic Audio

Tasks:
- Add functional interior lighting controls.
- Establish basic normal and emergency lighting states if appropriate.
- Add limited machinery and vessel ambience to test the interior.
- Keep audio and lighting functional rather than creating the finished horror atmosphere.

Acceptance criteria:
- Lighting controls work predictably.
- Basic audio supports the sense of operating a vessel.
- These features do not distract from remaining core functionality.

## Milestone 19 — Damage and Flooding Prototype

Tasks:
- Decide which limited damage or flooding behaviours are essential to the intended game.
- Prototype one simple, testable failure case.
- Consider how damage affects compartments or systems.
- Avoid building a complex simulation before a focused prototype proves its value.

Acceptance criteria:
- The chosen failure case can be triggered and tested.
- Its effects are understandable.
- It does not introduce a constant survival-management loop.

## Milestone 20 — Submarine Completion Review

Tasks:
- Review the submarine's exterior, movement, handling, interior and systems as one experience.
- Test the vehicle in a plain, controlled test environment.
- Identify missing functionality and usability problems.
- Polish only the elements that materially improve the submarine.
- Document what is complete, what remains limited and what is deliberately deferred.

Acceptance criteria:
- The submarine can be operated reliably.
- Core movement, navigation and interior interactions work together.
- The important onboard systems included in the prototype are understandable and testable.
- The submarine is a sufficiently complete foundation on which to build the wider game.

### Phase 4 Gate — Submarine First-Development Complete

This is the major gate for the vehicle-first approach. Do not begin full underwater world production until the submarine has passed this review and the developer explicitly accepts the result.

---

# Phase 5 — Underwater World and Exploration

**Goal:** Build the environment around the completed submarine and make it useful for discovering and investigating the underwater world.

## Milestone 21 — Underwater Test Environment

Tasks:
- Create a compact underwater test area.
- Add a seabed, terrain variation and a few points of interest.
- Establish underwater lighting and visibility.
- Add simple environmental audio.
- Test submarine movement, sonar and external cameras in the environment.

Acceptance criteria:
- The submarine can navigate the test area.
- Terrain and points of interest are readable.
- Sonar and external cameras work in the environment.
- Performance is acceptable for the current target hardware.

## Milestone 22 — External Exploration Prototype

Tasks:
- Create a basic airlock sequence.
- Allow the player to prepare for an external excursion.
- Implement a limited underwater movement mode.
- Provide basic visibility and interaction outside the submarine.
- Keep the excursion short and focused.

Acceptance criteria:
- The player can leave and return to the submarine.
- The airlock transition works reliably.
- The player can reach and interact with a simple external objective.
- The mechanic does not become a separate resource-gathering loop.

## Milestone 23 — Evidence Collection

Tasks:
- Create interactable evidence objects.
- Support a small number of evidence types, such as audio logs and written records.
- Allow recovered evidence to be reviewed in the submarine.
- Track which evidence has been collected.
- Present concise information without interrupting exploration unnecessarily.

Acceptance criteria:
- Evidence can be discovered and collected.
- Collected evidence remains available for review.
- Collection state is preserved for the current play session.
- Optional evidence does not block the main objective unless explicitly designed to do so.

### Phase 5 Gate

The player should be able to detect a point of interest, navigate towards it, inspect it and recover evidence.

---

# Phase 6 — Horror and Narrative

**Goal:** Turn the exploration prototype into a distinctive psychological horror experience.

## Milestone 24 — AI Companion Foundation

Tasks:
- Establish the AI's role and communication methods.
- Implement basic dialogue or message delivery.
- Add mission-related announcements.
- Establish consistent, helpful baseline behaviour.
- Keep dialogue content separate from core submarine control logic.

Acceptance criteria:
- The AI can communicate reliably.
- Messages can be triggered by mission events.
- The player can distinguish routine system announcements from personal dialogue.

## Milestone 25 — Communications and Recordings

Tasks:
- Add incoming messages or transmissions.
- Support recovered voice recordings.
- Introduce basic playback controls.
- Associate evidence with relevant mission locations.
- Establish a consistent approach to timestamps and metadata.

Acceptance criteria:
- The player can receive and review communications.
- Recordings can be discovered and replayed.
- Narrative information is presented clearly.

## Milestone 26 — Psychological Event Foundation

Tasks:
- Implement a small set of controlled audio anomalies.
- Add a small set of visual or camera anomalies.
- Support event triggers based on location or progression.
- Ensure events can be tested repeatedly.
- Avoid random effects that make story continuity unreliable.

Acceptance criteria:
- Events trigger under defined conditions.
- Events do not break navigation or core gameplay.
- The player can distinguish ordinary system behaviour from deliberately unusual events over time.

## Milestone 27 — AI Interference

Tasks:
- Allow the AI to provide misleading or incomplete information at specific story moments.
- Introduce restricted systems or withheld recordings.
- Create a clear progression from helpful to suspicious behaviour.
- Ensure interference is narratively motivated.
- Preserve enough player agency to investigate alternatives.

Acceptance criteria:
- AI behaviour changes at intended points.
- Interference does not make the game impossible to complete.
- The player has evidence or context that makes the AI's behaviour worth questioning.

## Milestone 28 — Environmental Storytelling

Tasks:
- Create a small abandoned research location.
- Add evidence that tells a coherent story.
- Use environmental details to support recovered recordings.
- Establish a consistent visual language for the previous expeditions.
- Avoid relying entirely on written documents.

Acceptance criteria:
- The location communicates a clear sequence of events.
- Optional discoveries add context.
- The environment and recordings do not contradict the underlying story accidentally.

## Milestone 29 — Progression-Driven Events

Tasks:
- Trigger selected events through depth, discoveries or mission progression.
- Support changes to previously visited areas.
- Add a small number of carefully staged sonar or communications anomalies.
- Ensure event order remains coherent.
- Add debugging tools or logs where useful for testing.

Acceptance criteria:
- Events occur at intended progression points.
- Revisiting a location can produce a meaningful change.
- Events do not repeatedly trigger inappropriately.

### Phase 6 Gate

The prototype should now have a recognisable horror identity: a believable submarine, a suspicious AI, coherent evidence and a controlled escalation of unexplained events.

---

# Phase 7 — Complete Game

**Goal:** Deliver a compact, complete and polished story experience.

## Milestone 30 — First Complete Zone / Vertical Slice

Tasks:
- Combine submarine operation, navigation, sonar and evidence collection.
- Build one small exploration area.
- Include one abandoned research location.
- Add a small sequence of AI interactions.
- Add one psychological event.
- Provide a clear beginning and conclusion for the slice.

Acceptance criteria:
- The slice takes approximately 15–20 minutes to play.
- The core loop is understandable without external instructions.
- Exploration is interesting enough to encourage further investigation.
- The horror moment is effective without relying on constant jump scares.
- Major bugs and usability problems are documented.

**Review gate:** Reassess scope and core gameplay before building the remaining zones.

## Milestone 31 — Remaining Depth Zones

Tasks:
- Build additional handcrafted exploration areas.
- Give each area a distinct visual and audio identity.
- Add primary objectives and optional discoveries.
- Introduce new evidence and environmental storytelling.
- Reuse systems where appropriate without making every zone feel identical.

Acceptance criteria:
- Each zone has a clear purpose.
- New locations add meaningful information or gameplay.
- The total world remains within the intended scope.

## Milestone 32 — Main Storyline

Tasks:
- Establish the definitive underlying explanation for the signal and previous expeditions.
- Create the main mission sequence.
- Place evidence in a deliberate order.
- Connect AI behaviour to the central mystery.
- Review all recordings, logs and environmental clues for consistency.

Acceptance criteria:
- The main story has a clear beginning, escalation and conclusion.
- Important discoveries are supported by clues.
- The player can understand the central mystery by the end, even if some ambiguity remains intentional.

## Milestone 33 — Final Act and Ending

Tasks:
- Build the final exploration area.
- Resolve the AI conflict.
- Reveal the source or nature of the signal.
- Implement the intended ending.
- Consider alternative outcomes only if they add meaningful value and fit the remaining scope.

Acceptance criteria:
- The ending follows from the established story.
- The player receives a satisfying conclusion.
- No essential narrative thread is accidentally left unresolved.

## Milestone 34 — Audio and Visual Polish

Tasks:
- Improve submarine materials, lighting and environmental detail.
- Add suitable animations and interaction feedback.
- Polish sonar, camera and control-station presentation.
- Add final sound design and carefully placed music.
- Improve transitions and environmental atmosphere.

Acceptance criteria:
- Visual and audio improvements support readability and atmosphere.
- Important controls remain understandable.
- Performance remains acceptable.

## Milestone 35 — Testing and Optimisation

Tasks:
- Complete full playthroughs.
- Fix progression blockers and major bugs.
- Test save/load behaviour if included.
- Check interaction and control edge cases.
- Profile performance in representative environments.
- Review accessibility and usability.
- Prepare a release build and documentation.

Acceptance criteria:
- The game can be completed from beginning to end.
- No known critical progression blockers remain.
- Performance is acceptable on the chosen target hardware.
- The release build has been tested independently of the development editor.

---

## 4. Current Starting Point

The project has been freshly created as an Unreal Engine C++ First Person template, with a separate Git repository.

The first development task is to inspect the actual project and confirm its existing classes, input setup, build configuration and reusable template functionality.

Do not assume the template has a particular class structure or input implementation without inspecting it.

The first Codex task should be inspection and a proposed implementation plan only. Do not modify files until the developer has reviewed and approved that plan.

After inspection, begin with the earliest incomplete milestone. Do not jump ahead to submarine movement until the actor foundation and project setup are understood.

## 5. Definition of Done for Every Milestone

A milestone is complete only when:

- The requested functionality is implemented.
- The project compiles successfully.
- Relevant automated tests pass, where applicable.
- Manual test instructions have been provided and followed by the developer.
- Known limitations are documented.
- Changes are limited to the milestone's scope.
- The developer has accepted the result.
- A suitable Git commit has been created after acceptance.
