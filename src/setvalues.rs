use crate::logger;
use std::ffi::CString;

use crate::ffi;
use crate::formatter;

pub fn execute_set(
parameter: String,
datatype: String,
value: String,
)
{
logger::log(
"entered execute_set"
);

logger::log(
    &format!(
        "set parameter: {}",
        parameter
    )
);

logger::log(
    &format!(
        "set datatype: {}",
        datatype
    )
);

logger::log(
    &format!(
        "set value: {}",
        value
    )
);

let c_param =
    CString::new(parameter.clone()).unwrap();

let c_type =
    CString::new(datatype.clone()).unwrap();

let c_value =
    CString::new(value.clone()).unwrap();

logger::log(
    "calling dmcli_set_value"
);

let ret = unsafe {

    ffi::dmcli_set_value(
        c_param.as_ptr(),
        c_type.as_ptr(),
        c_value.as_ptr(),
    )
};

if ret != 0
{

    logger::log(
        "set operation failed"
    );

    formatter::print_error(
        "set",
        &parameter,
    );

    return;
}

logger::log(
    "set operation successful"
);

println!(
    "parameter : {}",
    parameter
);

println!(
    "type      : {}",
    datatype
);

println!(
    "value     : {}",
    value
);

println!();

println!(
    "set operation successful"
);

logger::log(
    "execute_set completed"
);

}