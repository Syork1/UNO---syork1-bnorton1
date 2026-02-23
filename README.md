Sabian York, Ben Norton

Our program is a multiplayer game of uno that can be played against (an)other player(s)
using the same computer, or against one (or more) of four bots, listed from easiest to hardest:
DumbBot, RandomBot, SmartBot, and CheatBot.

All input is validated, and there are no known errors.


Here is the grade we believe we have earned:

Main program - Great(40pts) - All input is validated and the program is sufficiently complex.

Testing program - TBD

Has-A relationship - 3x Great(20pts) - Card, Deck, and Player are all implement as Has-a
relationships: Main Has-A Deck and Player, and Deck Has-A Card.

Is-A relationship - 4x Great(20pts) - CheatBot, SmartBot, RandomBot, and DumbBot are all child classes
of Player. They all overload takeTurn and activateCardEffects, and each one has a different playstyle.

File Input - TBD

Style/documentation - Default(0pts) - All headers have javadocs style documentation and code
has inline comments where needed.

Video - Good(0pts) - Video is informative and goes over entire program.
Lifespan of project - :) (0pts) - Initial commit was around a week ago, and project has been
worked on over 3+ days

