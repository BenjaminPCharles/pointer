#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>

#ifdef __linux__
    #include <stdlib.h>
#endif

#ifdef __APPLE__
    #import <Foundation/Foundation.h>
    #import <AppKit/AppKit.h>
#endif

#ifdef _WIN32
    #include <windows.h>
#endif

void showNotification(const char *title, const char *body) 
{
    // Windows
    #ifdef _WIN32
        WCHAR wszTitle[1024];
        WCHAR wszBody[1024];
        MultiByteToWideChar(CP_UTF8, 0, title, -1, wszTitle, 1024);
        MultiByteToWideChar(CP_UTF8, 0, body, -1, wszBody, 1024);

        int ret = MessageBoxW(NULL, wszBody, wszTitle, MB_OK);
        if (ret == 0) 
        {
            fprintf(stderr, "Failed to show notification\n");
        }
    #endif

    // Linux
    #ifdef __linux__
        char command[1024];
        snprintf(command, sizeof(command), "notify-send '%s' '%s'", title, body);
        system(command);
    #endif

    // Apple
    #ifdef __APPLE__
        NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
        NSUserNotification *notification = [[NSUserNotification alloc] init];
        notification.title = [NSString stringWithUTF8String:title];
        notification.informativeText = [NSString stringWithUTF8String:body];
        NSUserNotificationCenter *center = [NSUserNotificationCenter defaultUserNotificationCenter];
        [center deliverNotification:notification];
        [pool drain];
    #endif
}

int display_notification_by_os(const char *message) 
{
    struct utsname info;

    if (uname(&info) != 0) 
    {
        perror("uname");
        return 1;
    }

    if (strcmp(info.sysname, "Darwin") == 0) 
    {
        showNotification("Pointer", message);
    } else if (strcmp(info.sysname, "Linux") == 0) 
    {
        showNotification("Pointer", message);
    } else if (strcmp(info.sysname, "Windows") == 0) 
    {
        showNotification("Pointer", message);
    } else 
    {
        printf("Système d'exploitation non reconnu : %s\n", info.sysname);
    }

    return 0;
}