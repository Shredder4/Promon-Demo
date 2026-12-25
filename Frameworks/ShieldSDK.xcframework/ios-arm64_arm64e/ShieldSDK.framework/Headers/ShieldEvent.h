#import <Foundation/Foundation.h>



@protocol PRMShieldEventDelegate <NSObject>
@optional
/// This method is called when the Shield SDK has determined whether the device that the application runs on is jailbroken.
- (void)jailbreakStatus:(BOOL)isJailbroken NS_SWIFT_NAME(jailbreak(status:)) API_UNAVAILABLE(macos);

/// This method is called when the Shield SDK has determined wheather the device that the application runs on has changed its VPN status.
- (void)VPNDetectionStatus:(BOOL)isConnected NS_SWIFT_NAME(VPNDetection(status:)) API_UNAVAILABLE(macos);

/// This method is called when the Shield SDK has determined whether the device is currently on a phone call.
- (void)activePhoneCallStatus:(BOOL)isOnCall NS_SWIFT_NAME(activePhoneCall(status:)) API_UNAVAILABLE(macos, tvos);

/// This method is called when the Shield SDK has determined the app is running on a Mac and SIP is disabled.
- (void)systemIntegrityProtectionStatus:(BOOL)isSipDisabled NS_SWIFT_NAME(systemIntegrityProtection(status:)) API_UNAVAILABLE(tvos);

/// This method is called when the Shield SDK has determined whether the host application was repackaged.
- (void)repackagingStatus:(BOOL)isRepackaged NS_SWIFT_NAME(repackaging(status:));

/// This method is called when the Shield SDK has determined whether a debugger is attached to the host application.
- (void)debuggerStatus:(BOOL)isDebugged NS_SWIFT_NAME(debugger(status:));

/// This method is called when the Shield SDK has determined whether the host application is being recorded.
- (void)screenRecordingStatus:(BOOL)isRecorded NS_SWIFT_NAME(screenRecording(status:)) API_UNAVAILABLE(macos);

/// This method is called when the Shield SDK has determined whether developer mode is enabled on the device. Below iOS
/// 16 this method will always return false, on 16 and above it will return true depending on the developer mode setting.
- (void)developerModeStatus:(BOOL)isEnabled NS_SWIFT_NAME(developerMode(status:)) API_UNAVAILABLE(macos, tvos);

/// This method is called when the Shield SDK has determined that the application is being run in an emulator.
- (void)emulatorDetected API_UNAVAILABLE(macos);

/// This method is called when the Shield SDK discovers that a screenshot has been taken of the application.
- (void)screenshotDetected API_UNAVAILABLE(macos);

/// This method is called when Shield has prevented an untrusted library from being injected into the application during runtime.
- (void)libraryInjectionPrevented API_DEPRECATED("Won't trigger on iOS/tvOS 17, macOS 14 and later", ios(10.0, 17.0), tvos(10.0, 17.0), macos(10.12, 14.0));

/// This method is called when Shield has detected that there are untrusted libraries in the process.
- (void)libraryInjectionDetected;

/// This method is called when Shield has detected that there are hooking frameworks in the process.
- (void)hookingFrameworksDetected;


@end
