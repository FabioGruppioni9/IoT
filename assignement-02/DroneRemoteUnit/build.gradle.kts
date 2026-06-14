plugins {
    java
    application
}

group   = "it.unibo"
version = "1.0"

application {
    mainClass.set("it.unibo.Main")
}

repositories {
    mavenCentral()
}

dependencies {
    implementation(fileTree("libs") { include("*.jar") })
}

tasks.jar {
    manifest {
        attributes["Main-Class"] = "it.unibo.Main"
    }
    from(configurations.runtimeClasspath.get().map {
        if (it.isDirectory) it else zipTree(it)
    })
    duplicatesStrategy = DuplicatesStrategy.EXCLUDE
}