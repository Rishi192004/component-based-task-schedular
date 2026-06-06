#pragma once
namespace testing {
namespace internal {
class Notification {
public:
    Notification() = default;
    void Notify() {}
    void WaitForNotification() {}
};
}
}
