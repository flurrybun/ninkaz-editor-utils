### <c-8BC81A>1.6.3 (12/31/2026)</c>

- Fixed some properties being incorrectly truncated to zero decimal places
- Fixed visual rounding issues in Multi-Edit preview window

### <c-B6C81A>1.6.2 (12/21/2026)</c>

- Fixed crash on Android when removing a group from an object

### <c-C8AE1A>1.6.1 (12/19/2026)</c>

- Fixed pulse trigger color/group ID being reset upon opening its trigger menu
- Fixed Multi-Edit menu inputs being improperly rounded
- Fixed the quick paste keybind not working

### <c-C8821A>1.6.0 (12/18/2026)</c>

- Updated to <c-FFDBB2>**Geode v6 (2.2091)**</c>
- <c-FFD6B2>**Fully rewrote the Multi-Edit menu**</c> with several new features such as a random direction, sequence operator, and support for linked groups
- Added <c-FFD1B2>**Multi-Edit support to the edit object menu**</c>, now working on group IDs, editor layers, and z order
- Improved the look and feel of Multi-Edit to make it feel more up-to-date
- Removed Add Random Groups and Universal Next Free Buttons, as they're now redundant

### <c-C8561A>1.5.7 (7/21/2026)</c>

- Fixed stale Multi-Edit button crashing in HSV live overlay
- Fixed BetterEdit's paste state keybind not working (again)
- Fixed the paste state button staying invisible when backing out of the Improved Paste State menu

### <c-C82A1A>1.5.6 (5/2/2026)</c>

- Fixed edit object menu crashing on iOS

### <c-C81A35>1.5.5 (5/1/2026)</c>

- Reenabled Multi-Edit HSV on all platforms
- Fixed incompatibility with Tinker causing menu buttons to shift after pasting state
- Fixed BetterEdit's paste state keybind opening multiple popups
- Fixed the reset button in Advanced Filter sometimes causing weird UI updates

### <c-C81A60>1.5.4 (3/5/2026)</c>

- Fixed crash when applying groups in Add Random Groups
- Fixed crash when closing HSV live overlay with an input selected
- Fixed inputs passing through HSV live overlay
- Fixed next free material button always returning 0 if any objects have a negative material ID
- Fixed item IDs being limited to 0-999 in Multi-Edit

### <c-C81A8B>1.5.3 (3/2/2026)</c>

- Temporarily disabled Multi-Edit HSV on all platforms except Windows due to TulipHook bug
- Fixed Multi-Edit HSV not preserving absolute saturation/brightness
- Fixed several crashes with the live HSV overlay

### <c-C81AB6>1.5.2 (2/25/2026)</c>

- Updated to <c-FDB2FF>**Geode v5 (2.2081)**</c>
- Added number inputs to all HSV widgets
- Fixed Named Editor Group buttons being removed in some triggers
- Fixed Add Random Groups popup having an enter animation

### <c-AE1AC8>1.5.1 (1/14/2026)</c>

- Added <c-E9B2FF>**ranges and series**</c> to Advanced Filter
- Fixed crash when using Multi-Edit with HSV
- Fixed HSV sometimes showing as NaN
- Fixed Multi-Edit not working in shake, animate, and follow player Y triggers
- Fixed next free button overlapping buttons in edit area trigger
- Fixed next free button not showing in some inputs
- Fixed labels being too long in follow trigger

### <c-821AC8>1.5.0 (1/8/2026)</c>

- Added <c-D9B2FF>**select all button**</c> to Advanced Filter
- Added <c-D3B2FF>**next free collision block, item, timer, control, and material ID**</c> buttons
- Added next free buttons to trigger menus which previously lacked them, such as alpha and collision
- Fixed Saw Rotation Preview displaying incorrectly on non-16:9 aspect ratios
- Fixed Hide UI button not working on desktop
- Fixed softlock with Multi-Edit in advanced follow
- Fixed Multi-Edit not setting several inputs in advanced follow
- Fixed Multi-Edit not setting copy color ID inputs
- Fixed quick paste button overriding the last used preset
- Fixed objects being unselectable after pasting position state
- Fixed visual errors after pasting editor layer state
- Fixed object editor layer updating after pasting object ID state
- Fixed incorrect label shown when using the opacity slider with Hide UI enabled in alpha trigger

Additionally, Multi-Edit was rewritten from scratch yet again because the first rewrite wasn't very good whoops.

### <c-561AC8>1.4.0 (6/29/2025)</c>

- Added <c-C3B2FF>**Saw Rotation Preview**</c>
- Added fix for vanilla bug where touch, count, instant count, random, camera zoom, camera offset, camera edge, and on death trigger menus only support one trigger
- Added setting to change the hide trigger UI key, since AZERTY keyboard layouts use shift for number keys
- Bumped Geode version to support JIT-less iOS
- Fixed Multi-Edit HSV incorrectly showing mixed state when there is none
- Fixed crash when using BetterEdit's Paste State keybind

### <c-2A1AC8>1.3.3 (5/4/2025)</c>

- Fixed Android crash when using a slider in particle triggers <c-9CA0AF>(thank you again [hiimjasmine00](user:7466002)!)</c>
- Fixed overlapping inputs causing multiple Multi-Edit popups to appear

### <c-1A35C8>1.3.2 (5/3/2025)</c>

- Added button to quickly paste default state in the Advanced Paste State menu
- Added setting to disable Advanced Paste State
- Fixed Multi-Edit mode being completely broken <c-9CA0AF>(my bad yall)</c>
- Fixed guides not appearing when using a slider in particle triggers

### <c-1A60C8>1.3.1 (5/1/2025)</c>

- Added <c-B2DAFF>**iOS support**</c>
- Added Mac support for right clicking on inputs to open Multi-Edit mode <c-9CA0AF>(thank you [hiimjasmine00](user:7466002)!)</c>
- Fixed crash when opening Advanced Paste State menu
- Fixed crash with Multi-Edit mode when there are no valid objects

### <c-1A8BC8>1.3.0 (4/24/2025)</c>

- Added <c-B2E8FF>**Advanced Paste State**</c>
- Added <c-B2EDFF>**Multi-Edit mode to HSV sliders**</c>
- Added Hide UI and Multi-Edit support to <c-B2F2FF>**particle triggers, collision triggers, and collision blocks**</c>
- Fixed Multi-Edit not setting follow mod X and Y
- Fixed minor visual bugs with next free group buttons
- Fixed mixed buttons not hiding properly in move triggers

Additionally, Multi-Edit mode and Hide UI were rewritten from scratch. You won't notice anything as a user, but under the hood they're now much more stable and reusable!

### <c-1AB6C8>1.2.1 (2/16/2025)</c>

- Added <c-B2FFFD>**next free button**</c> to target & center group controls
- Added ability to right click on an input to enter Multi-Edit mode (Windows only)
- Fixed crashes caused by entering an invalid string into a number input

### <c-1AC8AE>1.2.0 (1/31/2025)</c>

- Added <c-B2FFE9>**Improved Select Filter**</c>
- Fixed unclickable button in Add Random Groups popup
- Fixed crash when enabling Multi-Edit mode after hiding the UI
- Fixed sliders being low opacity after hiding the UI

### <c-1AC882>v1.1.1 (1/2/2025)</c>

- Fixed duration controls being limited to whole numbers in Improved Edit Triggers Popup

### <c-1AC856>1.1.0 (1/1/2025)</c>

- Updated to <c-B2FFC9>**Geode v4 (2.2074)**</c>
- Added <c-B2FFC5>**Multi-Edit Mode**</c> to triggers
- Added <c-B2FFC1>**Improved Edit Triggers Popup**</c>
- Added <c-B2FFBD>**Hide UI**</c> button to triggers
- Removed 10 group limit in Add Random Groups popup

### <c-1AC82A>1.0.0 (3/30/2024)</c>

- Added <c-B4FFB2>**Add Random Groups**</c>
