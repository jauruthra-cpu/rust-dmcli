use crate::logger;
use std::ffi::{CString, CStr};
use std::os::raw::c_char;

use crate::ffi;
use crate::formatter;

pub fn execute_get(parameters: Vec<String>) {

logger::log(
    "getvalue command executing..."
);

for parameter in parameters {

    logger::log(
        &format!(
            "processing parameter: {}",
            parameter
        )
    );

    if parameter.ends_with('.') {

        logger::log(
            "namespace query detected"
        );

        let c_namespace =
            CString::new(
                parameter.clone()
            ).unwrap();

        let ret = unsafe {

            ffi::dmcli_get_namespace_values(
                c_namespace.as_ptr()
            )
        };

        if ret != 0 {

            formatter::print_error(
                "namespace query",
                &parameter,
            );
        }
        else {

            logger::log(
                "namespace query successful"
            );
        }

        continue;
    }

    logger::log(
        "single parameter get detected"
    );

    let c_param =
        CString::new(
            parameter.clone()
        ).unwrap();

    let mut buffer =
        vec![0 as c_char; 1024];

    let ret = unsafe {

        ffi::dmcli_get_value(
            c_param.as_ptr(),
            buffer.as_mut_ptr(),
            1024,
        )
    };

    if ret != 0 {

        formatter::print_error(
            "get",
            &parameter,
        );

        continue;
    }

    logger::log(
        "get operation successful"
    );

    let value = unsafe {

        CStr::from_ptr(
            buffer.as_ptr()
        )
    };

    match value.to_str() {

        Ok(v) => {

            logger::log(
                "decoded parameter value successfully"
            );

            println!(
                "{} => {}",
                parameter,
                v
            );
        }

        Err(_) => {

            logger::log(
                "failed to decode parameter value"
            );

            println!(
                "{} => <decode error>",
                parameter
            );
        }
    }
}

logger::log(
    "execute_get completed"
);

}