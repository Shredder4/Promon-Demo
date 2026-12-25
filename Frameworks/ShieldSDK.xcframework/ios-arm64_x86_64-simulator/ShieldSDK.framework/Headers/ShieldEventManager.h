#import <Foundation/Foundation.h>

#import "ShieldEvent.h"


NS_ASSUME_NONNULL_BEGIN
/// Promon PRMShieldEventManager for receiving Shield security events
@interface PRMShieldEventManager : NSObject
/// Return the shared PRMShieldEventManager
@property (class, readonly, nonatomic) PRMShieldEventManager *shared;

/// Return the array of observers
@property (retain, atomic, readonly) NSArray<id<PRMShieldEventDelegate>> *observers;


/// Return the shared PRMShieldEventManager
+ (instancetype)sharedManager;
- (instancetype)init __unavailable;

/**
 *  This selector adds a new observer that will be informed when Shield
 *  performs security checks. You can add as many observers as you
 *  like. *Note:* that any observers added will be kept alive and will
 *  receive callbacks for as long as the app is running. The observer must
 *  conform to the PRMShieldEventDelegate protocol.
 */
- (void)addObserver:(id<PRMShieldEventDelegate>)anObserver NS_SWIFT_NAME(add(observer:));
- (void)removeObserver:(id<PRMShieldEventDelegate>)anObserver NS_SWIFT_NAME(remove(observer:));

@end
NS_ASSUME_NONNULL_END
