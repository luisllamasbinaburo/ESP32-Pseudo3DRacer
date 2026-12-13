// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Canvas.h"
namespace world {
class Scene:public Canvas {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    size_t memoryBytes() const { return sizeof(*this)+2*W*H; }
    void steer(int direction);
    void demo() { bot_=true; }
    int lap() const;
    bool finished() const { return distance_>=3*config::TrackLength; }
    float position() const { return lane_; }
    float speed() const { return speed_; }
private:
    struct Rival { float distance,lane,speed; };
    Rival rivals_[12]{};
    float speed_=0,distance_=0,lane_=0;
    int steer_=0,flash_=0;
    bool bot_=false,release_=false;
    uint32_t carry_=0,ms_=0;
    void reset();
    void step();
    void car(int x,int y,int r,Color paint);
    void palm(int x,int y,int h);
    void draw();
};
}
