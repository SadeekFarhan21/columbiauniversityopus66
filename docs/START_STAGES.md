# The stages of a start, for the form of 'Test this device' (load 12)

`engine.stages` (web/loader.js) holds them when somebody is in; whole milliseconds since the list of files was there, 0: has not happened (or not yet). Nothing in it says anything about a person. To be sent as one field `start`, server first, for it refuses what it does not know.

| in the form | from | what it is for | bounds |
|---|---|---|---|
| `list` | `stages.list` | until the list was there: the way to the server, before everything else | 0 to 600000, whole |
| `byte` | `stages.byte` | the last byte of what one waits for: the line | the same |
| `world` | `stages.world` | all blocks and pictures are put together: the page's own work | the same |
| `enter` | `stages.enter` | the player pressed Enter; in the test the page does it at once | the same |
| `picture` | `stages.picture` | the programs of the first picture are made; `picture` far behind both `byte` and `world` means the driver's compiler | the same |
| `in` | `stages.in` | one is in | the same |
| `grass`, `skyline` | `stages.grass`, `stages.skyline` | when the engine took them up | the same |
| `all` | `stages.all` | nothing is missing any more; send after `engine.whole` | the same |
| `slow` | `engine.slowest` | longest step of the engine before one was in, ms | 0 to 600000, one decimal |
| `net` | `engine.fetched / 1e6` | MB from the net; `mb` (there already) less this is what lay in the browser's store | 0 to 4000, one decimal |
| `cores` | `navigator.hardwareConcurrency` | how many helpers there can be | 0 to 256, whole |

Whether the driver had the programs from last time no browser says. It shows in two visits of the same device: `picture - max(byte, world)` is near zero when it had them. So the page should ask for the test to be done twice, or send `kept` (there already) with it.
