#import <Foundation/Foundation.h>

#import "ShieldCallback.h"


NS_ASSUME_NONNULL_BEGIN
__deprecated_msg("This class has been replaced by PRMShieldEventManager.")
@interface ShieldCallbackManager : NSObject
@property (class, readonly, nonatomic) ShieldCallbackManager *shared;

+ (instancetype)sharedManager;
- (instancetype)init __unavailable;

// This selector adds a new observer that will be informed when Shield
// performs security checks. You can add as many observers as you
// like. Note that any observers added will be kept alive and will
// receive callbacks for as long as the app is running.
//
// If you want to remove an observer, use the new PRMShieldEventManager instead.
+ (void)addObserver:(id<ShieldCallback>)anObserver __deprecated;
- (void)addObserver:(id<ShieldCallback>)anObserver;

// Please note that this method is deprecated and will be removed in the future.
//
// This method is calling addObserver under the hood. Note that any observers added
// will be kept alive and will receive callbacks for as long as the app is running.
//
// If you want to remove an observer, use the new PRMShieldEventManager instead.
+ (void)setObserver: (id<ShieldCallback>) observer __attribute__((deprecated));

// Please note that this method is deprecated and will be removed in the future.
//
// This method will not do anything. If you want to remove an observer,
// use the the new PRMShieldEventManager instead.
+ (void)removeObserver __attribute__((deprecated));

@end
NS_ASSUME_NONNULL_END
