use crate::logger;

pub fn print_help()
{
logger::log(
"entered print_help"
);

println!("dmcli-rust commands:");
println!();

println!("getvalues <parameter>");
println!("setvalues <parameter> <type> <value>");
println!("help");

println!();

logger::log(
    "help menu displayed"
);


}

pub fn print_error(
operation: &str,
target: &str,
)
{
logger::log(
    "entered print_error"
);
logger::log(
&format!(
"error occurred in operation: {}",
operation
)
);


logger::log(
    &format!(
        "error target: {}",
        target
    )
);

println!();

println!(
    "error {} failed",
    operation
);

println!(
    "target: {}",
    target
);

println!();

}
