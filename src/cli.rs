use crate::logger;

pub enum DmcliCommand {


GetValues(Vec<String>),

SetValues(String, String, String),

Help,

Unknown,


}

pub fn parse_command(args: &[String]) -> DmcliCommand {


logger::log(
    "entered parse_command"
);

if args.len() < 2 {

    logger::log(
        "no command arguments provided"
    );

    return DmcliCommand::Help;
}

logger::log(
    &format!(
        "command received: {}",
        args[1]
    )
);

match args[1].as_str() {

    "getvalues" => {

        logger::log(
            "getvalues command detected"
        );

        if args.len() < 3 {

            logger::log(
                "getvalues missing parameters"
            );

            return DmcliCommand::Unknown;
        }

        let parameters = args[2..].to_vec();

        logger::log(
            "getvalues parsing completed"
        );

        DmcliCommand::GetValues(parameters)
    }

    "setvalues" => {

        logger::log(
            "setvalues command detected"
        );

        if args.len() < 5 {

            logger::log(
                "setvalues missing arguments"
            );

            return DmcliCommand::Unknown;
        }

        logger::log(
            "setvalues parsing completed"
        );

        DmcliCommand::SetValues(
            args[2].clone(),
            args[3].clone(),
            args[4].clone(),
        )
    }

    "help" => {

        logger::log(
            "help command detected"
        );

        DmcliCommand::Help
    }

    _ => {

        logger::log(
            "unknown command detected"
        );

        DmcliCommand::Unknown
    }
}


}