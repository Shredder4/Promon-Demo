#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@interface PRMShieldInsight : NSObject

@property (class, readonly, nonatomic) PRMShieldInsight *shared;

/** The singleton object providing the insight API.
 */
+ (instancetype)sharedInsight;

- (instancetype)init __unavailable;

/** Set the "custom_data" field of insight reports.
 *
 * All insight messages sent after this method is called will have the
 * "custom_data" field set to 'data'. The custom data will be stored
 * on persistent storage so that when the app is restarted, the same
 * data will be included in the insight messages even if this method
 * has not been called.
 *
 * This data will never be sent to Promon; it is only for the use of
 * Promon's customers.
 *
 * Note that if insight is configured to send data immediately after
 * starting up, it is likely that the app will not have had time to
 * call this method yet. In this case the message will then contain
 * the custom data set in a previous instance of the app. Or no custom
 * data at all, if this method has never been called.
 *
 * There may be a limit to how much data can be passed to this method.
 * The limit is guaranteed to be at least 1 MiB. If more data than the
 * limit is passed to this method, any data beyond the limit will be
 * ignored.
 */
- (void)setCustomData:(NSData *)data;

@end
NS_ASSUME_NONNULL_END
