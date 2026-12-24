# The Hadal Project — Game Concept

**Document status:** Working concept  
**Working title:** The Hadal Project  
**Genre:** First-person psychological horror / deep-sea exploration  
**Target experience:** Approximately 3–5 hours for the initial complete game  
**Engine direction:** Unreal Engine 5, C++  
**Design approach:** Small, testable milestones; handcrafted environments; controlled scope

---

## 1. High Concept

The Hadal Project is a compact, story-driven submarine horror game about descending into an unexplored ocean trench to investigate the disappearance of previous research expeditions.

The player operates a specialised deep-sea research submarine. They move physically around its interior, interact with control stations, use sonar and external cameras, investigate underwater locations, and recover evidence.

As the player descends, the environment becomes more hostile and the evidence increasingly difficult to explain. The submarine's onboard AI, initially a helpful mission assistant, begins withholding information and interfering with the expedition.

**Core promise:** Curiosity draws the player deeper; the discoveries make them increasingly reluctant to continue.

## 2. Creative Pillars

1. **Exploration over resource gathering.** Discoveries, navigation and investigation drive progression. Avoid crafting, base building and repetitive material collection.
2. **A submarine that feels like a place.** The player walks between stations and physically operates equipment rather than navigating a collection of menus.
3. **Psychological horror over constant combat.** Build unease through sound, uncertainty, environmental changes and unreliable information.
4. **Believable deep-sea foundations.** The vessel, instruments, pressure, navigation and environment should feel grounded, even as unexplained events emerge.
5. **A compact handcrafted world.** Use distinct exploration areas and meaningful points of interest instead of a huge seamless ocean.
6. **Mystery with internal consistency.** Strange events should eventually form a coherent pattern. Do not rely on random anomalies without narrative purpose.

## 3. Player Experience

The intended gameplay loop is:

1. Navigate the submarine towards a destination or sonar contact.
2. Detect and inspect something unusual.
3. Investigate a wreck, research station, geological feature or other point of interest.
4. Recover evidence such as recordings, logs or research data.
5. Learn something that changes the player's understanding of the expedition.
6. Decide where to investigate next and continue the descent.

Exploration should provide optional discoveries without making every point of interest mandatory.

## 4. Submarine Gameplay

### Hybrid interaction model

The intended finished experience allows the player to walk around the submarine and interact with dedicated stations. The submarine is controlled through these stations rather than through a permanently fixed cockpit view.

Initial areas to consider:

| Area | Purpose |
|---|---|
| Cockpit / navigation station | Steering, propulsion and depth control |
| Sonar station | Detecting, tracking and inspecting contacts |
| Communications station | AI dialogue, incoming messages and recordings |
| Research area | Reviewing recovered evidence and mission information |
| Machinery area | Monitoring power, pressure and mechanical condition |
| Airlock | Preparing for occasional external excursions |
| Quarters | Personal logs and quieter narrative moments |

These are design targets, not a requirement to build every room immediately. Start with the smallest layout that proves the walk-around interaction model.

### Helm control

The player can operate the submarine in two ways. Only one mode controls the vessel at a time.

**Autopilot** is for travelling. At the Helm panel, the player can:
- Set a desired heading and throttle, then engage or disengage propulsion.
- Set a target depth and engage depth hold.

The submarine then continues on its own while the player leaves the Helm and walks around.

**Manual control** is for close work, such as navigating around structures, approaching points of interest and manoeuvring in confined spaces. The player sits in the pilot's chair and controls the submarine directly:
- The throttle, forward or reverse, stays where the player sets it.
- Steering applies only while the control is held.
- Diving and surfacing apply only while the control is held. The submarine then keeps its current depth.

**Switching modes** must not stop the submarine abruptly:
- Sitting down gives manual control at the current speed and depth.
- Standing up returns to autopilot, which holds the current speed, heading and depth.

Longer-term intentions, not immediate requirements:
- Gradual turning, acceleration and deceleration.
- Navigation or sensor malfunctions as part of the horror.

### Systems and survival

Pressure, power, oxygen and mechanical condition may create occasional decisions or emergencies. They must not become a constant maintenance grind.

Avoid:
- Repetitive resource collection.
- Crafting trees.
- Base building.
- Frequent busywork repairs.
- Punishing survival meters that distract from exploration.

Upgrades, if included, should be limited and story-driven. They should unlock new exploration possibilities rather than create an ongoing resource economy.

## 5. World Structure

Use a semi-open structure: handcrafted exploration areas connected by a directed descent. Each area should have a clear primary objective, a small number of optional points of interest, and a route towards the next area.

Provisional depth zones:

### Zone 1 — Continental Shelf
- Introduce the mission, submarine and AI.
- Teach movement, navigation and basic instruments.
- Establish a mostly believable underwater environment.
- Introduce the first abandoned equipment or evidence.

### Zone 2 — Twilight Zone
- Introduce an abandoned research facility.
- Recover evidence from a previous expedition.
- Introduce unusual sonar contacts.
- Establish the first meaningful disagreement with the AI.

### Zone 3 — The Abyss
- Discover a submarine wreck or another major expedition site.
- Increase environmental and communications uncertainty.
- Introduce evidence that contradicts official mission records.
- Escalate the unexplained phenomena.

### Zone 4 — Hadal Zone
- Create a much darker and more oppressive environment.
- Let the AI become openly obstructive.
- Use carefully controlled changes to familiar spaces and instruments.
- Increase psychological horror without relying on constant jump scares.

### Zone 5 — The Origin
- Reach the source of the signal.
- Reveal the relationship between the signal, previous expeditions and the AI.
- Resolve the central mystery.
- Provide a conclusion that follows from the player's discoveries and decisions.

The names and exact number of zones are provisional. Build one convincing area before committing to all five.

## 6. Horror Design

Do not begin with constant disturbances. Establish normal behaviour first so that deviations are noticeable.

Potential systems:
- **Audio anomalies:** sounds or voices appear to come from unexpected locations.
- **Visual anomalies:** camera feeds show something that is not visible through the viewport.
- **AI manipulation:** missing information, misleading instructions or restricted systems.
- **Environmental changes:** a familiar room contains an unfamiliar object or detail.
- **Time inconsistencies:** timestamps and recordings do not agree.
- **Sonar anomalies:** contacts appear where they should not, move unexpectedly or seem to originate inside the vessel.

Avoid a conventional sanity meter unless later testing demonstrates a clear gameplay benefit. Psychological events should support the story and create uncertainty, not randomly punish the player.

## 7. Narrative Foundation

### Initial premise

An unusual signal is detected from the deepest part of a remote ocean trench. Its origin is unknown. Multiple research expeditions are sent to investigate, but none return successfully.

The player is assigned to a subsequent expedition. The official mission is to investigate the missing crews, recover research and identify the signal's source.

The submarine's AI is responsible for navigation, environmental monitoring and mission assistance. It initially behaves as a dependable companion, but becomes increasingly reluctant to discuss certain discoveries.

### Central questions

1. What did the previous expeditions discover?
2. Why is the AI withholding information or obstructing the player?
3. What is producing the signal?

Keep the definitive answers open during early prototyping. Before writing the full mission sequence, establish an underlying explanation and a clue structure so the story remains consistent.

### Narrative delivery

Prefer environmental storytelling and concise recordings over long exposition. Each major discovery should add information, complicate an earlier assumption or create a meaningful new question.

Potential evidence:
- Voice recordings.
- Research logs.
- Navigation data.
- Camera footage.
- Damaged equipment.
- Contradictory mission records.

## 8. Scope Boundaries

### Include in the intended game
- First-person movement inside the submarine.
- Physical interaction with control stations.
- Submarine navigation and depth control.
- Sonar and external camera systems.
- Handcrafted underwater exploration areas.
- Evidence collection and review.
- An AI companion.
- Psychological and environmental horror.
- A complete beginning, middle and ending.

### Exclude from the initial scope
- Large seamless open world.
- Crafting and base building.
- Extensive resource gathering.
- Traditional combat systems.
- Complex creature AI.
- Multiplayer.
- Large upgrade and inventory economies.

These exclusions can be reconsidered only if a tested prototype gives a strong reason to do so.

## 9. Visual and Audio Direction

Aim for an industrial, utilitarian research submarine with a mixture of analogue gauges and older digital displays. Interiors should feel cramped, functional and lived-in.

Visual direction:
- Restrained blue-green underwater lighting.
- Dark environments with carefully controlled visibility.
- Practical work lights and emergency red lighting.
- Research facilities that feel industrial and abandoned.
- Unexplained forms revealed sparingly rather than shown clearly.

Audio direction:
- Hull creaks and structural groans.
- Pumps, fans, relays and machinery.
- Sonar pings and radio interference.
- Distant underwater sounds.
- Sparse music and deliberate periods of silence.

Sound should create anticipation and uncertainty. Avoid using constant music to announce every frightening moment.

## 10. First Vertical Slice

Before expanding to all depth zones, build a 15–20 minute representative slice containing:
- A working, controllable submarine.
- A small walkable interior.
- One compact underwater exploration area.
- A sonar contact that leads the player to an abandoned research site.
- A small number of recoverable recordings or logs.
- One carefully staged AI interaction that makes the player question its intentions.

The vertical slice should prove that operating the submarine, exploring and uncovering evidence are enjoyable and atmospheric.

## 11. Development Philosophy — Submarine First

Development will follow a vehicle-first approach.

**The submarine is developed as the primary playable object before the surrounding game world is built.** Early work should concentrate on the submarine's physical structure, movement, handling, controls and onboard functionality. The aim is to establish a convincing, controllable submarine before investing time in underwater environments, exploration locations, horror encounters or story content.

The early submarine prototype may use simple placeholder geometry and a plain test space. The test space exists only to develop and verify the submarine; it is not the beginning of the finished world.

The intended order is:

1. Establish the submarine's physical form and component layout.
2. Implement and test movement, steering, diving and surfacing.
3. Refine handling so the vessel feels heavy and deliberate.
4. Develop the submarine's internal spaces and player movement.
5. Add control stations and onboard systems.
6. Test and polish the submarine as a complete playable vehicle.
7. Only then begin building the underwater world and the wider horror experience.

This is a development order, not a change to the intended finished game. The original exploration, narrative and horror vision remains in place.

## 12. Design Principles for Development

- Prefer a working, testable feature over an elaborate unfinished system.
- Use placeholder art until the gameplay is proven.
- Keep systems modular where that reduces coupling, but avoid premature abstraction.
- Do not add features simply because they are technically interesting.
- Keep the mystery coherent and clue-driven.
- Protect the game's central loop from survival busywork.
- Treat the roadmap as a sequence of gates, not a promise to implement every proposed feature.
- Keep early development focused on the submarine itself. Do not build world content simply to make the prototype look more complete.
