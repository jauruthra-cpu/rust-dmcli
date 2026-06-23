fn main() {
    println!("cargo:rustc-link-search=native=.");

    println!("cargo:rustc-link-lib=static=wrapper");

    println!("cargo:rustc-link-lib=dylib=ccsp_common");
    println!("cargo:rustc-link-lib=dylib=dbus-1");
    println!("cargo:rustc-link-lib=dylib=safec");
    println!("cargo:rustc-link-lib=dylib=pthread");
    println!("cargo:rustc-link-lib=dylib=crypto");
    println!("cargo:rustc-link-lib=dylib=rdkloggers");
    println!("cargo:rustc-link-lib=dylib=breakpadwrapper");
}
