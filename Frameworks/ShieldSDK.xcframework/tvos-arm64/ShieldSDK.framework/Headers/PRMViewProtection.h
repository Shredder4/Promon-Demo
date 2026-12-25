#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// Configuration object for customizing view protection behavior.
///
/// This class provides various configuration options for view protection,
/// allowing you to specify how content should be protected during screen recording,
/// mirroring, or other scenarios where content privacy is required.
///
/// Use this class to create custom protection configurations that can be
/// applied to either the entire screen or specific layers. The configuration
/// determines what to display instead of the protected content.
///
/// @code
/// // Create a configuration using a solid black color
/// PRMViewProtectionConfig *blackConfig = [PRMViewProtectionConfig configWithColor:[UIColor blackColor]];
///
/// // Create a configuration using a custom image
/// UIImage *privacyImage = [UIImage imageNamed:@"privacy_mask"];
/// PRMViewProtectionConfig *imageConfig = [PRMViewProtectionConfig configWithImage:privacyImage];
///
/// // Create a configuration using a custom view
/// UIView *customOverlay = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 100, 100)];
/// customOverlay.backgroundColor = [UIColor redColor];
/// PRMViewProtectionConfig *viewConfig = [PRMViewProtectionConfig configWithView:customOverlay];
/// @endcode
@interface PRMViewProtectionConfig : NSObject

/// Returns the default view protection configuration.
///
/// The default configuration replaces the protected content with a solid color.
/// The color is chosen to match the system color theme:
/// - Uses white color in light mode
/// - Uses black color in dark mode
///
/// @return A default instance of PRMViewProtectionConfig.
///
/// @code
/// PRMViewProtectionConfig *defaultConfig = [PRMViewProtectionConfig defaultConfig];
/// [[PRMViewProtection shared] enableViewProtectionWithConfig:defaultConfig];
/// @endcode
+ (instancetype)defaultConfig NS_SWIFT_NAME(default());

/// Creates a view protection configuration with a specified overlay color.
///
/// This method creates a configuration that uses a solid color overlay
/// to protect content. The color will be applied as a full-screen overlay
/// when protection is enabled.
///
/// @param color A UIColor (iOS) instance used as the overlay.
/// @return A configured instance of PRMViewProtectionConfig.
///
/// @code
/// // Create a black overlay
/// PRMViewProtectionConfig *blackConfig = [PRMViewProtectionConfig configWithColor:[UIColor blackColor]];
///
/// PRMViewProtectionConfig *transparentConfig = [PRMViewProtectionConfig configWithColor:blackConfig];
/// @endcode
+ (instancetype)configWithColor:(UIColor *)color NS_SWIFT_NAME(config(color:));

/// Creates a view protection configuration using an image overlay.
///
/// This method creates a configuration that uses a custom image as an overlay
/// to protect content. The image will be scaled to cover the entire protected area.
///
/// @param image A UIImage (iOS) used as an overlay.
/// @return A configured instance of PRMViewProtectionConfig.
///
/// @code
/// // Create configuration with a privacy mask image
/// UIImage *maskImage = [UIImage imageNamed:@"privacy_overlay"];
/// PRMViewProtectionConfig *imageConfig = [PRMViewProtectionConfig configWithImage:maskImage];
/// @endcode
+ (instancetype)configWithImage:(UIImage *)image NS_SWIFT_NAME(config(image:));

/// Creates a view protection configuration using a custom view.
///
/// This method creates a configuration that uses a custom UIView as an overlay.
/// The view will be added to the view hierarchy when protection is enabled.
///
/// @param view A UIView (iOS) instance to be layered for protection.
/// @return A configured instance of PRMViewProtectionConfig.
///
/// @code
/// // Create a custom overlay view
/// UIView *customView = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 100, 100)];
/// customView.backgroundColor = [UIColor redColor];
/// customView.layer.cornerRadius = 50;
/// PRMViewProtectionConfig *viewConfig = [PRMViewProtectionConfig configWithView:customView];
/// @endcode
+ (instancetype)configWithView:(UIView *)view NS_SWIFT_NAME(config(view:));

@end

/// Singleton responsible for applying screen capture protection.
///
/// This class provides functionality to protect sensitive content from being
/// captured during screen recording, mirroring, or other scenarios where
/// content privacy is required. It can protect the content of an app or
/// specific layers within your app.
///
/// The protection can be enabled/disabled dynamically based on your app's needs.
///
/// @attention All methods in this class must be called on the main UI thread.
///
/// @code
/// // Enable protection for all windows
/// [[PRMViewProtection shared] enableViewProtection];
///
/// // Enable protection with custom configuration
/// PRMViewProtectionConfig *config = [PRMViewProtectionConfig configWithColor:[UIColor blackColor]];
/// [[PRMViewProtection shared] enableViewProtectionWithConfig:config];
///
/// // Disable protection when no longer needed
/// [[PRMViewProtection shared] disableViewProtection];
///
/// // Protect a specific view's layer
/// [[PRMViewProtection shared] enableLayerProtection:self.sensitiveView.layer];
///
/// // Disable protection for the same layer when no longer needed
/// [[PRMViewProtection shared] disableLayerProtection:self.sensitiveView.layer];
///
/// @endcode
@interface PRMViewProtection : NSObject

/// Marks a CALayer as invisible and/or a CALayer only visible in screen captures.
///
/// This method will make `layer` not be visible in screen captures,
/// while making `replacement` visible only in screen captures.
/// Thus, if `layer` and `replacement` are covering the same part of the screen,
/// the apparent effect is that `layer` will be replaced by `replacement` whenever the screen is captured.
///
/// @code
/// UIImage *privacyImage = [UIImage imageNamed:@"security_overlay"];
/// UILabel *label = [[UILabel alloc] init];
/// label.text = @"Hello, Secret World!";
/// [PRMViewProtection hideInScreenshots:label.layer showInScreenshots:privacyImage.layer];
/// @endcode
+ (void) hideInScreenshots:(nullable CALayer *)layer showInScreenshots:(nullable CALayer *)replacement NS_SWIFT_NAME(hideInScreenshots(_:show:));

/// Resets the provided CALayer back to the default behavior.
///
/// @code
/// UIImage *privacyImage = [UIImage imageNamed:@"security_overlay"];
/// UILabel *label = [[UILabel alloc] init];
/// label.text = @"Hello, Normal World!";
/// [PRMViewProtection hideInScreenshots:label.layer showInScreenshots:privacyImage.layer];
/// [PRMViewProtection reset:label.layer];
/// @endcode
+ (void) reset:(CALayer *)layer;

/// Shared singleton instance of PRMViewProtection.
///
/// @return The shared instance of PRMViewProtection.
///
/// @code
/// PRMViewProtection *protection = [PRMViewProtection shared];
/// [protection enableViewProtection];
/// @endcode
+ (instancetype)shared NS_SWIFT_NAME(shared());

/// Enables screen protection with the default configuration.
///
/// This method applies the protection to all windows using the
/// default configuration. The protection will prevent content from being
/// captured during screen recording or mirroring.
///
/// The protection is applied to all windows that exist at the moment
/// this method is called. Any new windows created after calling this
/// method will not automatically be protected.
///
/// @note The protection is applied immediately and will remain active until
/// explicitly disabled using disableViewProtection.
/// @note This method must be called on the main thread.
/// @note This method should typically be called once when the app starts,
///       not repeatedly in response to events like screen recording detection
///       or view lifecycle methods.
///
/// @code
/// // Enable protection once when app starts (recommended)
/// - (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {
///     [[PRMViewProtection shared] enableViewProtection];
///     return YES;
/// }
///
/// // Alternative: Enable protection in AppDelegate or early in app lifecycle
/// - (void)setupViewProtection {
///     [[PRMViewProtection shared] enableViewProtection];
/// }
/// @endcode
- (void)enableViewProtection;

/// Enables screen protection using the provided configuration.
///
/// This method applies the protection to all windows using the
/// specified configuration. This allows you to customize the appearance
/// and behavior of the protection overlay.
///
/// @param config A `PRMViewProtectionConfig` instance that defines how
///               the protection should be applied.
/// @note This method must be called on the main thread.
///
/// @code
/// // Enable the protection with a solid black color
/// PRMViewProtectionConfig *blackConfig = [PRMViewProtectionConfig configWithColor:[UIColor blackColor]];
/// [[PRMViewProtection shared] enableViewProtectionWithConfig:blackConfig];
///
/// // Enable the protection with a custom image
/// UIImage *privacyImage = [UIImage imageNamed:@"security_overlay"];
/// PRMViewProtectionConfig *imageConfig = [PRMViewProtectionConfig configWithImage:privacyImage];
/// [[PRMViewProtection shared] enableViewProtectionWithConfig:imageConfig];
///
/// // Enable the protection with a custom view
/// UIView *customOverlay = [[UIView alloc] init];
/// customOverlay.backgroundColor = [UIColor redColor];
/// PRMViewProtectionConfig *viewConfig = [PRMViewProtectionConfig configWithView:customOverlay];
/// [[PRMViewProtection shared] enableViewProtectionWithConfig:viewConfig];
/// @endcode
- (void)enableViewProtectionWithConfig:(PRMViewProtectionConfig *)config;

/// Disables any previously applied protection.
///
/// This method removes the protection from all windows, restoring
/// normal visibility. Call this method when protection is no longer needed.
///
/// @note If no protection was previously enabled, this method has no effect.
/// @note This method will NOT disable protection for specific layers that were
///       enabled using enableLayerProtection. You must call disableLayerProtection
///       separately for each protected layer.
/// @note This method must be called on the main thread.
///
/// @attention: disableViewProtection does NOT affect layer-specific protection
/// @code
/// - (void)cleanupProtection {
///     // This only disables screen-level protection
///     [[PRMViewProtection shared] disableViewProtection];
///
///     // You must explicitly disable layer protection separately
///     [[PRMViewProtection shared] disableLayerProtection:self.sensitiveView.layer];
///     [[PRMViewProtection shared] disableLayerProtection:self.passwordField.layer];
/// }
/// @endcode
- (void)disableViewProtection;

/// Enables layer-level protection on the specified layer.
///
/// This method applies protection to a specific layer (e.g., CALayer) rather
/// than a window. This is useful for protecting individual views
/// or components while leaving other parts of the screen unprotected.
///
/// @param layer A layer you want to protect.
/// @note This method must be called on the main thread.
///
/// @code
/// // Protect a specific view's layer
/// [[PRMViewProtection shared] enableLayerProtection:self.sensitiveView.layer];
///
/// // Disable protection for the same layer when no longer needed
/// [[PRMViewProtection shared] disableLayerProtection:self.sensitiveView.layer];
///
/// // Protect a table view's layer
/// [[PRMViewProtection shared] enableLayerProtection:self.tableView.layer];
///
/// // Protect a button's layer
/// [[PRMViewProtection shared] enableLayerProtection:self.submitButton.layer];
/// @endcode
- (void)enableLayerProtection:(CALayer *)layer;

/// Enables layer protection with a custom configuration.
///
/// This method applies protection to a specific layer using the provided
/// configuration. This allows you to customize how protection is applied
/// to individual layers.
///
/// @param layer The target layer to protect.
/// @param config A configuration defining how protection is applied.
/// @note This method must be called on the main thread.
///
/// @code
/// // Protect a view with a custom color
/// PRMViewProtectionConfig *redConfig = [PRMViewProtectionConfig configWithColor:[UIColor redColor]];
/// [[PRMViewProtection shared] enableLayerProtection:self.creditCardView.layer withConfig:redConfig];
///
/// // Protect a view with a custom image
/// UIImage *warningImage = [UIImage imageNamed:@"warning_overlay"];
/// PRMViewProtectionConfig *imageConfig = [PRMViewProtectionConfig configWithImage:warningImage];
/// [[PRMViewProtection shared] enableLayerProtection:self.passwordField.layer withConfig:imageConfig];
///
/// // Protect a view with a custom view
/// UIView *customView = [[UIView alloc] init];
/// customView.backgroundColor = [UIColor yellowColor];
/// PRMViewProtectionConfig *viewConfig = [PRMViewProtectionConfig configWithView:customView];
/// [[PRMViewProtection shared] enableLayerProtection:self.sensitiveLabel.layer withConfig:viewConfig];
/// @endcode
- (void)enableLayerProtection:(CALayer *)layer withConfig:(PRMViewProtectionConfig *)config;

/// Disables layer protection on the specified layer.
///
/// This method removes protection from a specific layer, restoring normal
/// visibility for that layer while leaving other protections intact.
///
/// @param layer The layer to unprotect.
/// @note This method must be called on the main thread.
///
/// @code
/// // Remove protection from a specific view
/// [[PRMViewProtection shared] disableLayerProtection:self.sensitiveView.layer];
///
/// // Remove protection when a view is no longer sensitive
/// - (void)markViewAsNonSensitive {
///     [[PRMViewProtection shared] disableLayerProtection:self.previouslySensitiveView.layer];
/// }
///
/// // Clean up all layer protection when needed
/// - (void)cleanupAllLayerProtection {
///     [[PRMViewProtection shared] disableLayerProtection:self.sensitiveView.layer];
///     [[PRMViewProtection shared] disableLayerProtection:self.passwordField.layer];
///     [[PRMViewProtection shared] disableLayerProtection:self.creditCardView.layer];
/// }
/// @endcode
- (void)disableLayerProtection:(CALayer *)layer;

@end

NS_ASSUME_NONNULL_END
