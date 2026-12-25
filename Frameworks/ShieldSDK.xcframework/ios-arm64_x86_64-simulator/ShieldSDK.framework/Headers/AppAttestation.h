#import <Foundation/Foundation.h>

__attribute__((visibility("default")))
@interface AppAttestation : NSObject

/**@param token The security token sent from the App Attestation token service.
 * @return The response to the particular security token encoded.
 *      This response shall be sent back to the App Attestation server for verification.
 *      If the application is not integrated with shield, the API just returns a plain text
 *      string with the token parameter.
*/
+ (nullable NSData *) check:(nonnull NSData *)token;

@end
