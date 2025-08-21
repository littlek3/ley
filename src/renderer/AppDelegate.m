//Objective-C: Cocoa アプリ起動処理
#import <Cocoa/Cocoa.h>
#import "AppView.h"

@interface AppDelegate : NSObject <NSApplicationDelegate>
@property (strong) NSWindow *window;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)aNotification {
    NSRect frame = NSMakeRect(100, 100, 800, 600);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                               styleMask:(NSWindowStyleMaskTitled |
                                                          NSWindowStyleMaskClosable |
                                                          NSWindowStyleMaskResizable)
                                                 backing:NSBackingStoreBuffered
                                                   defer:NO];
    [self.window setTitle:@"C++ + Cocoa UI"];
    [self.window setContentView:[[AppView alloc] initWithFrame:frame]];
    [self.window makeKeyAndOrderFront:nil];
}

@end