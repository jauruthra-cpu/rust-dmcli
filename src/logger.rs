use std::ffi::CString;

use crate::ffi;

pub fn log(message: &str)
{
let c_message =
CString::new(message).unwrap();

unsafe {

    ffi::logtofile(
        c_message.as_ptr()
    );
}

}
