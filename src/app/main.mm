// main.mm
#import <Cocoa/Cocoa.h>
#include <filesystem>
#include <vector>
#include <string>
#include <iostream>

struct FolderEntry {
    std::string name;
};

static std::vector<FolderEntry> g_folders;
static std::filesystem::path g_basePath = std::filesystem::current_path();
static NSString* g_statusMsg = nil;

@interface AppDelegate : NSObject <NSApplicationDelegate>
@property (strong) NSWindow* window;
@property (strong) NSTableView* tableView;
@property (strong) NSTextField* statusLabel;
@property (strong) NSTextField* inputField;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    NSRect frame = NSMakeRect(100, 100, 500, 400);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                              styleMask:(NSWindowStyleMaskTitled |
                                                         NSWindowStyleMaskClosable |
                                                         NSWindowStyleMaskResizable)
                                                backing:NSBackingStoreBuffered
                                                  defer:NO];
    [self.window setTitle:@"Finder風フォルダ作成UI (Cocoa)"];
    [self.window makeKeyAndOrderFront:nil];

    NSButton* reloadBtn = [[NSButton alloc] initWithFrame:NSMakeRect(20, 360, 80, 30)];
    [reloadBtn setTitle:@"再読み込み"];
    [reloadBtn setTarget:self];
    [reloadBtn setAction:@selector(reloadFolders:)];
    [self.window.contentView addSubview:reloadBtn];

    NSButton* newFolderBtn = [[NSButton alloc] initWithFrame:NSMakeRect(120, 360, 120, 30)];
    [newFolderBtn setTitle:@"新しいフォルダ"];
    [newFolderBtn setTarget:self];
    [newFolderBtn setAction:@selector(showNewFolderDialog:)];
    [self.window.contentView addSubview:newFolderBtn];

    self.statusLabel = [[NSTextField alloc] initWithFrame:NSMakeRect(20, 330, 460, 24)];
    [self.statusLabel setEditable:NO];
    [self.statusLabel setBezeled:NO];
    [self.statusLabel setDrawsBackground:NO];
    [self.window.contentView addSubview:self.statusLabel];

    self.tableView = [[NSTableView alloc] initWithFrame:NSMakeRect(20, 20, 460, 300)];
    NSTableColumn* col = [[NSTableColumn alloc] initWithIdentifier:@"name"];
    [col setWidth:460];
    [[col headerCell] setStringValue:@"フォルダ一覧"];
    [self.tableView addTableColumn:col];
    [self.tableView setDelegate:(id<NSTableViewDelegate>)self];
    [self.tableView setDataSource:(id<NSTableViewDataSource>)self];

    NSScrollView* scrollView = [[NSScrollView alloc] initWithFrame:NSMakeRect(20, 20, 460, 300)];
    [scrollView setDocumentView:self.tableView];
    [scrollView setHasVerticalScroller:YES];
    [self.window.contentView addSubview:scrollView];

    [self reloadFolders:nil];
}

- (NSInteger)numberOfRowsInTableView:(NSTableView *)tableView {
    return g_folders.size();
}

- (id)tableView:(NSTableView *)tableView objectValueForTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row {
    if (row < g_folders.size()) {
        return [NSString stringWithUTF8String:g_folders[row].name.c_str()];
    }
    return @"";
}

- (void)reloadFolders:(id)sender {
    g_folders.clear();
    try {
        for (auto& e : std::filesystem::directory_iterator(g_basePath)) {
            if (e.is_directory()) g_folders.push_back({ e.path().filename().string() });
        }
        g_statusMsg = @"再読み込み完了";
    } catch (...) {
        g_statusMsg = @"再読み込み失敗";
    }
    [self.statusLabel setStringValue:g_statusMsg];
    [self.tableView reloadData];
}

- (void)showNewFolderDialog:(id)sender {
    NSAlert* alert = [[NSAlert alloc] init];
    [alert setMessageText:@"新規フォルダ作成"];
    [alert addButtonWithTitle:@"作成"];
    [alert addButtonWithTitle:@"キャンセル"];

    self.inputField = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 200, 24)];
    [self.inputField setStringValue:@"New Folder"];
    [alert setAccessoryView:self.inputField];

    NSModalResponse resp = [alert runModal];
    if (resp == NSAlertFirstButtonReturn) {
        NSString* folderName = [self.inputField stringValue];
        std::filesystem::path target = g_basePath / std::string([folderName UTF8String]);
        try {
            if (std::filesystem::exists(target)) {
                g_statusMsg = [NSString stringWithFormat:@"すでに存在します: %@", folderName];
            } else {
                std::filesystem::create_directory(target);
                g_statusMsg = [NSString stringWithFormat:@"作成しました: %@", folderName];
            }
        } catch (...) {
            g_statusMsg = [NSString stringWithFormat:@"作成失敗: %@", folderName];
        }
        [self.statusLabel setStringValue:g_statusMsg];
        [self reloadFolders:nil];
    }
}

@end

int main(int argc, const char * argv[]) {
    @autoreleasepool {
        NSApplication* app = [NSApplication sharedApplication];
        AppDelegate* delegate = [[AppDelegate alloc] init];
        [app setDelegate:delegate];
        [app run];
    }
    return 0;
}
