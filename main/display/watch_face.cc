#include "watch_face.h"
#include <sys/time.h>
#include <esp_log.h>
#include <cmath>
#include <ctime>

#define TAG "WatchFace"

WatchFace::WatchFace(lv_obj_t* parent, int size) : size_(size) {
    root_ = lv_obj_create(parent);
    lv_obj_set_size(root_, size, size_);
    lv_obj_align(root_, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_opa(root_, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(root_, 0, 0);
    lv_obj_set_style_pad_all(root_, 0, 0);
    lv_obj_add_flag(root_, LV_OBJ_FLAG_HIDDEN);

    // Create background for continuous gradient glow
    bg_obj_ = lv_obj_create(root_);
    lv_obj_set_size(bg_obj_, size_, size_);
    lv_obj_center(bg_obj_);
    lv_obj_set_style_radius(bg_obj_, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(bg_obj_, 0, 0);
    lv_obj_set_style_bg_opa(bg_obj_, LV_OPA_COVER, 0);

    // Create a rim
    lv_obj_t* rim = lv_arc_create(root_);
    lv_obj_set_size(rim, size_, size_);
    lv_obj_center(rim);
    lv_arc_set_bg_angles(rim, 0, 360);
    lv_arc_set_angles(rim, 0, 360);
    lv_obj_set_style_arc_width(rim, 2, LV_PART_MAIN);
    lv_obj_set_style_arc_color(rim, lv_color_hex(0x222222), LV_PART_MAIN);
    lv_obj_remove_flag(rim, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(rim, 0, LV_PART_INDICATOR);
    lv_obj_set_style_opa(rim, 0, LV_PART_KNOB);

    // Create hands using line objects (safer and faster than draw callbacks)
    hour_line_ = lv_line_create(root_);
    lv_obj_set_style_line_width(hour_line_, 5, 0);
    lv_obj_set_style_line_color(hour_line_, lv_color_white(), 0);
    lv_obj_set_style_line_rounded(hour_line_, true, 0);

    min_line_ = lv_line_create(root_);
    lv_obj_set_style_line_width(min_line_, 3, 0);
    lv_obj_set_style_line_color(min_line_, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_line_rounded(min_line_, true, 0);

    sec_line_ = lv_line_create(root_);
    lv_obj_set_style_line_width(sec_line_, 2, 0);
    lv_obj_set_style_line_color(sec_line_, lv_color_hex(0xFF0000), 0);
    lv_obj_set_style_line_rounded(sec_line_, true, 0);

    timer_ = lv_timer_create([](lv_timer_t* timer) { ((WatchFace*)lv_timer_get_user_data(timer))->Update(); }, 33, this);
    lv_timer_pause(timer_);
}

WatchFace::~WatchFace() {
    if (timer_) {
        lv_timer_del(timer_);
    }
}

void WatchFace::Show() {
    lv_obj_remove_flag(root_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(root_);
    if (timer_) lv_timer_resume(timer_);
}

void WatchFace::Hide() {
    lv_obj_add_flag(root_, LV_OBJ_FLAG_HIDDEN);
    if (timer_) lv_timer_pause(timer_);
}

void WatchFace::Update() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm tm;
    localtime_r(&tv.tv_sec, &tm);

    float h_angle = (tm.tm_hour % 12 + tm.tm_min / 60.0f) * 30.0f;
    float m_angle = (tm.tm_min + tm.tm_sec / 60.0f) * 6.0f;
    float s_angle = (tm.tm_sec + tv.tv_usec / 1000000.0f) * 6.0f;

    // Update background glow color smoothly
    uint16_t hue = (tv.tv_sec * 10 + tv.tv_usec / 100000) % 360; // 10 degrees per second
    lv_obj_set_style_bg_color(bg_obj_, lv_color_hsv_to_rgb(hue, 50, 40), 0); // serene dark glow

    int cx = size_ / 2;
    int cy = size_ / 2;
    int R  = size_ / 2 - 5;

    hour_points_[0] = { (lv_value_precise_t)cx, (lv_value_precise_t)cy };
    hour_points_[1] = { (lv_value_precise_t)(cx + (R*0.5f) * sinf(h_angle*M_PI/180.0f)), 
                        (lv_value_precise_t)(cy - (R*0.5f) * cosf(h_angle*M_PI/180.0f)) };
    lv_line_set_points(hour_line_, hour_points_, 2);

    min_points_[0] = { (lv_value_precise_t)cx, (lv_value_precise_t)cy };
    min_points_[1] = { (lv_value_precise_t)(cx + (R*0.8f) * sinf(m_angle*M_PI/180.0f)), 
                       (lv_value_precise_t)(cy - (R*0.8f) * cosf(m_angle*M_PI/180.0f)) };
    lv_line_set_points(min_line_, min_points_, 2);

    sec_points_[0] = { (lv_value_precise_t)cx, (lv_value_precise_t)cy };
    sec_points_[1] = { (lv_value_precise_t)(cx + (R*0.9f) * sinf(s_angle*M_PI/180.0f)), 
                       (lv_value_precise_t)(cy - (R*0.9f) * cosf(s_angle*M_PI/180.0f)) };
    lv_line_set_points(sec_line_, sec_points_, 2);
}
