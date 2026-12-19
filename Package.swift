// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "YFKirikiriCore",
    platforms: [
        .iOS(.v17),
    ],
    products: [
        .library(
            name: "YFKirikiriCore",
            targets: ["YFKirikiriCore"]
        ),
    ],
    targets: [
        .binaryTarget(
            name: "YFKirikiriCore",
            path: "YFKirikiriCore.xcframework"
        ),
    ]
)
