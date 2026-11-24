# September 11-12
Start of the project, very excited. Created the foundation of the raylib simulation (just a grid and padding and camera movement.) Afterwards, created the first basic unit which basically just runs towards the goals that it wants. They are conscious about strategic deceleration and changing directions. Within a certain range, the bots also intentionally avoid one another 

# September 13
Worked on the cuddling mechanism, and also changed the way the incentives are coded for future scalability and shared incentives. The system for incentives is more flexible is all im trying to say. The the toggling X for cuddling to exploration mechanism works well.

# September 14
Planned out and brainstormed ideas for how incentives and the environment will be structured. Figured the easiest thing to fix now would be the incentives system. Ended up being a very big day. Firstly, created incentives and their visual display (size meaning difficulty, number meaning interest), and marked as green when discovered. However, no influence of behavior just yet, that will come hopefully tomorrow or at least soon with the scouting->investigation cycle implemented. Incentives are placed randomly throughout the map.

Secondly, made the initial exploration burst behavior where each unit manages a certain slice (360/n degrees) of a certain radius in order to spread out work evenly and it randomly wanders around exploring. 

Lastly, implemented the vision tiles. Right now its just mainly for show and to demonstrate where the bots have went, but it will be useful in the future for if it gets turned into a game and theres unknown info.

Also in general just numerous small improvements to all sorts of systems very productive day.

# September 15
Today was definitely more of a conceptual work day, reason being after doing some more research regarding what Mars rovers actually do, I've realized that there are a LOT of issues with my representation of tasks being done. Primarily, that tasks done by a swarm of drones won't really be parallizable so whats needed is specialization in roles.

Because of this, I needed to change a lot of things, starting off with specialized role assignments (indicated by different unit colors) and different incentive requirements (indicated by the text box above when hovered). Each incentive would only need those # units to come together and work. Would probably also make planning easier.

Speaking of planning, also started basic work on a collective brain file that would determine priorities and assign them to the bots but no progress there yet.

# September 16-17th
Combined into one session because of how massive the change is. The primary difference that I'm tryign to build up towards basically is that instead of randomly going to points, the bots will fall into a predictable cycle of exploring, finding incentives, and then coming back, making a priority list, assigning tasks, and then going back out to visit them. 

I've been working on the incentive list for a long time and its hard as hell!! I made some very difficult to change architectural decisions and hard coded a lot of the movemeent decision making to be totally random at first because I just wanted to see something happen like 5 days ago. But thats coming back and biting me in the ass once i actually need the bots go to somewhere worthwhile.

I was having a lot of issues with desyncing between the units and the group as a whole, so to end off the two days I made a debug state tracker that shows the priority scores of each incentive and also the state/type of each unit. Its this decoupling thats really messing with me so hopefully this quick tool is gonna help fix that over the weekend.

# September 18th
Came to the realization that one of the biggest things that was biting my ass while working on this was the fact that I didn't actually need a unitState for the bot, since they're all shared across each bot. So there is no need for an individual state, and it was one of the biggest things that was holding me down. I struggled with this a LOT and even with the help of Claude to help me debug, so I eventually just tore everything out and created a new centralized groupstate system that takes in commands directly from main and assigns to all members. This helps remove the decoupling risk since how centralized it is. 

Also another thing was updating the debug screen to be more simple and also include scrolling functionality. 

# September 19th
Before today's work, my biggest focus is making it so that during the investigation phase, each unit will actually have to go do their tasks and shit. Here's the stepped plan for how im gonna do that:
    1. Create a shared list display on the debug sidebar
    2. Under each unit, an indented list of things they gotta do on the debug sidebar
    3. Actually making them go to the points, wait for all units to arrive, and then doing the task.

Ended up kind of procrastinating today, but I got some stuff done with unifying the unitmind code to use the same system as unit but not much.

# September 20-23rd
Sorry, not a ton of progress recently due to a sudden increase schoolwork as well as other things in life but I've been approaching a big problem that did warrant a lot of work. That being the issue with my algorithm not really understanding how to properly assign tasks to units lol. I redid the task assignment such that each unit gets equal work, and then made it so that each unit gets their own task bar as they work. The current issue with this right now is that you can't see when an incentive gets "finished", so I need to find a way to connect those. And a bunch of smaller changes.

# November 23rd
After seeing a picture of another Mars game that uses a more pastel, softer artstyle, I actually came up with a vision for the game that I think looks better. The inspiration is a 3D game named "Mars First Logistics", and although I specifically liked the contour idea I didn't take other inspiration yet. After seeing that, I made some changes to the camera by adding scrolling and getting ready for selection, and then implemented basic perlin noise. I'm not gonna commit it now as of writing this because there are a few AI-generated patches I need to review/edit, but it works. 

I like this approach to terrain much better since its a built in background and terrain feaure, also means I have to draw less 🎉🎉. Although, right now it is just purely perlin noise and I want it to be more varied (Its dense right now, I want to make it flatter regularly and only bring back this level of variation far from the map to make more challenging gp), but that's for another day.