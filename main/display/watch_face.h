#ifndef WATCH_FACE_H
#define WATCH_FACE_H

#include <lvgl.h>
#include <esp_timer.h>

class WatchFace {
public:
    WatchFace(lv_obj_t* parent, int size);
    ~WatchFace();

    void Show();
    void Hide();
    void Update();

private:
    lv_obj_t* root_;
    lv_obj_t* bg_obj_;
    lv_obj_t* hour_line_;
    lv_obj_t* min_line_;
    lv_obj_t* sec_line_;
    lv_point_precise_t hour_points_[2];
    lv_point_precise_t min_points_[2];
    lv_point_precise_t sec_points_[2];
    int size_;
    lv_timer_t* timer_;
};

#endif // WATCH_FACE_H
