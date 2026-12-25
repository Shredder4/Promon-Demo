#import <Foundation/Foundation.h>

__attribute__((visibility("default")))
@interface PRMSecureLocalStorage : NSObject

- (instancetype _Nullable) initWithAppGroup: (NSString* _Nonnull)appGroup;

+ (PRMSecureLocalStorage* _Nonnull) defaultStorage;

- (NSData* _Nullable) dataForKey: (NSString* _Nonnull)key;
- (void) setData: (NSData* _Nullable)data
          forKey: (NSString* _Nonnull)key NS_SWIFT_NAME(set(_:forKey:));
- (void) removeDataForKey: (NSString* _Nonnull)key;
- (void) removeDataForKeyAlt: (NSString* _Nonnull)key;

@end

