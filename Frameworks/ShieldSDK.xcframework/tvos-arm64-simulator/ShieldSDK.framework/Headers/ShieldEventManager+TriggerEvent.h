#import <Foundation/Foundation.h>
#import "ShieldEvent.h"
#import "ShieldEventManager.h"

NS_ASSUME_NONNULL_BEGIN

@protocol PRMShieldCallbackTestManagerProtocol <NSObject>
@optional
- (void)triggerJailbreakStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerEmulatorDetectedAfterDelay:(NSTimeInterval)delay;
- (void)triggerRepackagingStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerDebuggerStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerVPNDetectionStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerActivePhoneCallStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerLibraryInjectionPreventedAfterDelay:(NSTimeInterval)delay;
- (void)triggerLibraryInjectionDetectedAfterDelay:(NSTimeInterval)delay;
- (void)triggerHookingFrameworksDetectedAfterDelay:(NSTimeInterval)delay;

- (void)triggerScreenRecordStatusChanged:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerScreenshotDetectedAfterDelay:(NSTimeInterval)delay;
- (void)triggerDeveloperModeStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
@end

@interface PRMShieldEventManager (TriggerEvent) <PRMShieldCallbackTestManagerProtocol>
- (void)triggerJailbreakStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerEmulatorDetectedAfterDelay:(NSTimeInterval)delay;
- (void)triggerRepackagingStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerDebuggerStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerVPNDetectionStatus:(BOOL)status afterDelay:(NSTimeInterval)delay;
- (void)triggerActivePhoneCallStatus:(BOOL)status afterDelay:(NSTimeInterval)delay API_UNAVAILABLE(macos, tvos);
- (void)triggerLibraryInjectionPreventedAfterDelay:(NSTimeInterval)delay;
- (void)triggerLibraryInjectionDetectedAfterDelay:(NSTimeInterval)delay;
- (void)triggerHookingFrameworksDetectedAfterDelay:(NSTimeInterval)delay;

- (void)triggerScreenRecordStatusChanged:(BOOL)status afterDelay:(NSTimeInterval)delay API_UNAVAILABLE(macos);
- (void)triggerScreenshotDetectedAfterDelay:(NSTimeInterval)delay API_UNAVAILABLE(macos);
- (void)triggerDeveloperModeStatus:(BOOL)status afterDelay:(NSTimeInterval)delay API_UNAVAILABLE(macos);
@end

NS_ASSUME_NONNULL_END
