// CocoaWindow.mm
#import <Cocoa/Cocoa.h>
#import <OpenGL/gl3.h>
#include "IWindow.h"

@interface CocoaGLView : NSOpenGLView
@end

@implementation CocoaGLView
- (void)prepareOpenGL {
    [super prepareOpenGL];
    GLint swapInt = 1;
    [[self openGLContext] setValues:&swapInt forParameter:NSOpenGLCPSwapInterval];
    glClearColor(0.1, 0.2, 0.3, 1.0);
}
@end

class CocoaWindow : public IWindow {
public:
    CocoaWindow() : m_window(nil), m_glView(nil), m_shouldClose(false) {
        [NSApplication sharedApplication];
    }

    ~CocoaWindow() override {
        if (m_window) [m_window release];
    }

    bool create(int width, int height, const std::string& title) override {
        NSRect frame = NSMakeRect(100, 100, width, height);
        m_window = [[NSWindow alloc] initWithContentRect:frame
                                               styleMask:(NSWindowStyleMaskTitled |
                                                          NSWindowStyleMaskClosable |
                                                          NSWindowStyleMaskResizable)
                                                 backing:NSBackingStoreBuffered
                                                   defer:NO];
        [m_window setTitle:[NSString stringWithUTF8String:title.c_str()]];

        NSOpenGLPixelFormatAttribute attrs[] = {
            NSOpenGLPFAOpenGLProfile, NSOpenGLProfileVersion3_2Core,
            NSOpenGLPFAColorSize, 24,
            NSOpenGLPFAAlphaSize, 8,
            NSOpenGLPFADepthSize, 24,
            NSOpenGLPFADoubleBuffer,
            0
        };
        NSOpenGLPixelFormat* pf = [[NSOpenGLPixelFormat alloc] initWithAttributes:attrs];
        m_glView = [[CocoaGLView alloc] initWithFrame:frame pixelFormat:pf];
        [m_window setContentView:m_glView];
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

        [m_glView setNeedsDisplay:YES];
        [[m_glView openGLContext] makeCurrentContext];
    }

    void swapBuffers() override {
        [[m_glView openGLContext] flushBuffer];
    }

    bool shouldClose() const override { return m_shouldClose; }
    void getSize(int& w, int& h) const override {
        NSRect f = [m_window frame];
        w = f.size.width;
        h = f.size.height;
    }

private:
    NSWindow* m_window;
    NSOpenGLView* m_glView;
    bool m_shouldClose;
};