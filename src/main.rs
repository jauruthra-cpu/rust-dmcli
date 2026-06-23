mod logger;
mod cli;
mod ffi;
mod formatter;
mod getvalues;
mod setvalues;

use cli::{DmcliCommand, parse_command};

fn main()
{
logger::log(
"dmcli-rust application started"
);


logger::log(
    "initializing ccsp message bus"
);

unsafe {

    if ffi::dmcli_init() != 0
    {
        logger::log(
            "ccsp initialization failed"
        );

        eprintln!(
            "ccsp initialization failed"
        );

        return;
    }
}

logger::log(
    "ccsp initialization successful"
);

let args: Vec<String> =
    std::env::args().collect();

logger::log(
    "command line arguments collected"
);

match parse_command(&args)
{

    DmcliCommand::GetValues(params) =>
    {
        logger::log(
            "executing getvalues command"
        );

        getvalues::execute_get(params);
    }

    DmcliCommand::SetValues(
        param,
        datatype,
        value,
    ) =>
    {
        logger::log(
            "executing setvalues command"
        );

        setvalues::execute_set(
            param,
            datatype,
            value,
        );
    }

    DmcliCommand::Help =>
    {
        logger::log(
            "executing help  command"
        );

        formatter::print_help();
    }

    DmcliCommand::Unknown =>
    {
        logger::log(
            "unknown command received"
        );

        println!("unknown command");

        formatter::print_help();
    }
}

logger::log(
    "dmcli-rust execution completed"
);

}