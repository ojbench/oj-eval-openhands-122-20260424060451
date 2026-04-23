
#ifndef SRC_HPP
#define SRC_HPP

#include "event.h"
#include <vector>
#include <algorithm>
#include <iostream>

// Implementation of CustomNotifyLateEvent::GetNotification
inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
    // 1. First call the base class GetNotification(n)
    std::string base_notification = NotifyLateEvent::GetNotification(n);
    // 2. Call the generator function to get the custom string
    std::string custom_string = generator_(n);
    // 3. Concatenate the two strings
    return base_notification + custom_string;
}

class Memo {
 public:
  // 显示删除默认构造函数
  Memo() = delete;

  // 构造函数，参数duration表示需要模拟第1~duration小时的备忘录
  Memo(int duration) : current_time_(1), total_duration_(duration) {
    // Initialize the events vector
    events_.clear();
  }

  // 析构函数，需保证没有 memory leakage
  ~Memo() {
    // Clear all events to prevent memory leaks
    events_.clear();
  }

  // 向备忘录中加入一项事件。传入一个Event指针，需根据实际派生类类型进行具体操作
  void AddEvent(const Event *event) {
    if (event != nullptr) {
      events_.push_back(event);
      // Check if we missed any notifications for this event
      if (const NotifyBeforeEvent* notify_before = dynamic_cast<const NotifyBeforeEvent*>(event)) {
        // If we're at or past the pre-notification time but before the deadline
        if (current_time_ >= event->GetDeadline() - notify_before->GetNotifyTime() && 
            current_time_ < event->GetDeadline()) {
          std::cout << event->GetNotification(0) << std::endl;  // Pre-notification
        }
      }
    }
  }

  // 模拟时间流逝，进行下一个小时的事件提醒
  void Tick() {
    // Check for events that need notification at the current time
    for (const Event* event : events_) {
      if (event->IsComplete()) {
        continue;  // Skip completed events
      }
      
      // Check for NormalEvent - notify at deadline
      if (dynamic_cast<const NormalEvent*>(event)) {
        if (current_time_ == event->GetDeadline()) {
          std::cout << event->GetNotification(0) << std::endl;
        }
      }
      // Check for NotifyBeforeEvent - notify before deadline and at deadline
      else if (const NotifyBeforeEvent* notify_before = dynamic_cast<const NotifyBeforeEvent*>(event)) {
        if (current_time_ == event->GetDeadline() - notify_before->GetNotifyTime()) {
          std::cout << event->GetNotification(0) << std::endl;  // Pre-notification
        } else if (current_time_ == event->GetDeadline()) {
          std::cout << event->GetNotification(1) << std::endl;  // Deadline notification
        }
      }
      // Check for NotifyLateEvent - notify at deadline and periodically after
      else if (const NotifyLateEvent* notify_late = dynamic_cast<const NotifyLateEvent*>(event)) {
        if (current_time_ == event->GetDeadline()) {
          std::cout << event->GetNotification(0) << std::endl;  // Deadline notification
        } else if (current_time_ > event->GetDeadline()) {
          // Calculate how many hours late
          int hours_late = current_time_ - event->GetDeadline();
          // Check if it's time for a notification (based on frequency)
          if (hours_late % notify_late->GetFrequency() == 0) {
            int n = hours_late / notify_late->GetFrequency();
            std::cout << event->GetNotification(n) << std::endl;
          }
        }
      }
    }
    
    // Move to the next hour
    current_time_++;
  }

 private:
  std::vector<const Event*> events_;  // Store pointers to events
  int current_time_;                  // Current time (hour)
  int total_duration_;                // Total duration to simulate
};

#endif
