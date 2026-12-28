import UIKit
import ShieldSDK

@main
final class AppDelegate: UIResponder, UIApplicationDelegate, PRMShieldEventDelegate {
    var window: UIWindow?
    private let log = UITextView()

    func application(_ application: UIApplication,
                     didFinishLaunchingWithOptions options: [UIApplication.LaunchOptionsKey: Any]?) -> Bool {
        let controller = UIViewController()
        log.isEditable = false
        log.font = .systemFont(ofSize: 18)
        log.text = "Callbacks Shield :\n"
        controller.view = log

        window = UIWindow(frame: UIScreen.main.bounds)
        window?.rootViewController = controller
        window?.makeKeyAndVisible()

        PRMShieldEventManager.shared.add(observer: self)
        return true
    }

    func jailbreak(status isJailbroken: Bool) {
        log.text += "Jailbreak : \(isJailbroken)\n"
    }
    func screenshotDetected() {
        log.text += "Capture d’écran détectée\n"
    }

private func isVPNActive() -> Bool {
        guard let settings = CFNetworkCopySystemProxySettings()?.takeRetainedValue() as? [String: Any],
              let scoped = settings["__SCOPED__"] as? [String: Any] else { return false }
        let prefixes = ["utun", "tun", "tap", "ppp", "ipsec"]
        return scoped.keys.contains { name in prefixes.contains { name.hasPrefix($0) } }
    }
private func append(_ line: String) {
        DispatchQueue.main.async { self.log.text += line + "\n" }
    }

    
}
