// The map of the whole area, full screen, key M: assets/world/map.bin (tools/cook_map.py), drawn flat in the manner of a printed campus plan. Nothing is loaded, kept or done while it is shut.
#pragma once
#include "core.h"
#include "panel.h"
struct GLFWwindow;
namespace mapview {
enum Dot { FRIEND, WALKER }; struct Other { vec2 at; float yaw; std::string name; Dot kind = FRIEND; };      // somebody else on the map
bool open();                                      // it is there, or its keys are not let go yet: walking, menu and looking round wait
bool covers();                                    // it hides the whole picture: the world need not be drawn
void show(bool on); void you(vec2 at, float yaw); void others(std::vector<Other> all);      // radians, 0 = east
void poll(GLFWwindow* w, float dt, int fbw, int fbh);      // mouse, wheel, keys and gamepad
bool wheel(float clicks);                         // true: it was for the map
void pinch(vec2 at, vec2 by, float f);            // two fingers: the point between them and how far it went, in parts of the picture, and how much farther apart they are
struct Goal { vec2 at, look; bool set = false /* at is a place found by hand: stand there */; std::string name; }; bool going(Goal& g);      // true once, after a place was chosen
bool door(vec2 at, vec2& to, vec2& out);      // the main entrance of the building at that spot
std::vector<Goal> places();      // everything that has a name on the map, for --walk map
bool built(vec2 p);                               // is there a building on the map here?
void mini(unsigned into, int w, int h, float dt, vec2 mouse, std::vector<float>& hud, float left = 0); bool overMini();      // the small map at the top left while one walks: translucent, whole under a free mouse (x < 0: it is caught); a click there opens the sheet
bool where(vec3 at, std::string& name, std::string& sub);      // the hall or place at which somebody stands who looks as you() said, and whose it is; false: nowhere in particular, or the map was never read
int whereTest();      // part of PLACETEST=1; how many are wrong
void draw(unsigned into, int w, int h, float dt, std::vector<float>& hud, panel::Text text);      // the flat colours into this framebuffer, names and marks as triangles for the HUD
int test(const std::string& list, const std::string& dir, int w, int h, GLFWwindow* win, panel::Text text);      // --map LIST DIR: "name x y pixels-per-metre [chosen place]" a line, pictures without the world
}
