// CocoaWindow.mm
#import <Cocoa/Cocoa.h>
#include "IWindow.h"

class CocoaWindow : public IWindow {
public:
    CocoaWindow() : m_window(nil), m_shouldClose(false) {}
    virtual ~CocoaWindow() { if (m_window) [m_window release]; }

    bool create(int width, int height, const std::string& title) override {
        NSRect frame = NSMakeRect(100, 100, width, height);
        m_window = [[NSWindow alloc] initWithContentRect:frame
                                               styleMask:(NSWindowStyleMaskTitled |
                                                          NSWindowStyleMaskClosable |
                                                          NSWindowStyleMaskResizable)
                                                 backing:NSBackingStoreBuffered
                                                   defer:NO];
        [m_window setTitle:[NSString stringWithUTF8String:title.c_str()]];
        [m_window makeKeyAndOrderFront:nil];
        return true;
    }

    void update() override {
        NSEvent* event;
        while ((event = [NSApp nextEventMatchingMask:NSEventMaskAny
                                          untilDate:[NSDate distantPast]
                                             inMode:NSDefaultRunLoopMode
                                            dequeue:YES])) {
            [NSApp sendEvent:event];
        }
    }

    bool shouldClose() const override { return m_shouldClose; }
    void getSize(int& width, int& height) const override {
        NSRect f = [m_window frame];
        width = f.size.width; height = f.size.height;
    }

    void setOnCloseCallback(std::function<void()> cb) override {
        m_onClose = cb;
    }

private:
    NSWindow* m_window;
    bool m_shouldClose;
    std::function<void()> m_onClose;
};