use std::collections::HashSet;
use std::io::Read;
use std::fs::File;
use std::str::FromStr;
use regex::regex;

#[derive(Debug)]
enum Button {
    Append(i32),
    Multiply(i32),
    Divide(i32),
    Swap { from: char, to: char },
    Octal,
    Backspace
}

impl Button {
    fn transform(&self, num: i32) -> i32 {
        use Button::*;

        let transformed = match self {
            Append(x) => num*10 + x,
            Multiply(x) => num * x,
            Divide(x) => num / x,
            Swap { from, to } => {
                num
                    .to_string()
                    .chars()
                    .map(|c| if c == *from { *to } else { c })
                    .collect::<String>()
                    .parse()
                    .unwrap()
            },
            Octal => {
                format!("{:o}", num)
                    .parse()
                    .unwrap()
            },
            Backspace => num / 10
        };

        if transformed <= 9999 {
            transformed
        } else {
            num
        }
    }
}

impl std::str::FromStr for Button {
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        use Button::*;

        let append_regex = regex!(r"\[(\d+)\]");
        let multiply_regex = regex!(r"\[\*(\d+)\]");
        let divide_regex = regex!(r"\[/(\d+)\]");
        let swap_regex = regex!(r"\[(\d)->(\d)\]");
        let octal_regex = regex!(r"\[oct\]");
        let backspace_regex = regex!(r"\[bksp\]");

        if let Some(captures) = append_regex.captures(s) {
            Ok(Append(captures[1].parse().unwrap()))
        }
        else if let Some(captures) = multiply_regex.captures(s) {
            Ok(Multiply(captures[1].parse().unwrap()))
        }
        else if let Some(captures) = divide_regex.captures(s) {
            Ok(Divide(captures[1].parse().unwrap()))
        }
        else if let Some(captures) = swap_regex.captures(s) {
            Ok(Swap {
                from: captures[1].chars().next().unwrap(),
                to: captures[2].chars().next().unwrap()
            })
        }
        else if octal_regex.is_match(s) {  
            Ok(Octal)
        }
        else if backspace_regex.is_match(s) {
            Ok(Backspace)
        }
        else {
            Err(())
        }
    }

    type Err = ();
}

fn all_possible_times(buttons: &[Button], start: i32, max_steps: i32) -> HashSet<i32> {
    let mut times = HashSet::from([start]);

    for _ in 0..max_steps {
        let mut new_times = HashSet::new();

        for time in &times {
            for button in buttons {
                new_times.insert(button.transform(*time));
            }
        }

        let size_before = times.len();

        for nt in new_times {
            times.insert(nt);
        }

        if times.len() == size_before {
            break;
        }
    }

    times
}

fn main() {
    let mut file_str = String::new();

    let mut file = File::open("input.txt").expect("Could not open file");
    file.read_to_string(&mut file_str).expect("Could not read file");

    let buttons: Box<[Button]> =
        file_str
        .split_whitespace()
        .map(Button::from_str)
        .filter_map(Result::ok)
        .collect();

    let sum_of_times: i32 =
        all_possible_times(&buttons, 0, 3)
        .into_iter()
        .sum();

    let sum_of_all_possible: i32 =
        all_possible_times(&buttons, 0, i32::MAX)
        .into_iter()
        .sum();

    println!("{sum_of_times}");
    println!("{sum_of_all_possible}");
}
