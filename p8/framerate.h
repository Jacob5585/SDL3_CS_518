#ifndef __FRAMERATE_H__
#define __FRAMERATE_H__

#include <SDL3/SDL.h>

class FrameRate {
    public:
        FrameRate(unsigned fps = 30);
        void set_fps(unsigned fps);
        unsigned get_fps();
        void delay();
        Uint64 get_cnt();

    private:
        unsigned fps_;
        Uint64 start_;
        Uint64 frame_ns_;
        Uint64 cnt_ = 0;
};



#endif /* __FRAMERATE_H__ */