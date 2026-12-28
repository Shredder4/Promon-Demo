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

    func VpnDetected(status isVpnActive: Bool) {
	log.text += "VPN détecté\n"
    }



    
}
