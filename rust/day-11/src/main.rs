use regex::regex;
use std::fs::File;
use std::io::{BufRead, BufReader};
use std::str::FromStr;

enum Operation {
    Add(i64),
    Sub(i64),
}

impl Operation {
    fn execute(&self, acc: i64) -> i64 {
        use Operation::*;
        match self {
            Add(val) => acc + *val,
            Sub(val) => *val - acc,
        }
    }
}

enum Condition {
    Over(i64),
    Under(i64),
    Always,
}

impl Condition {
    fn should_execute(&self, acc: i64) -> bool {
        use Condition::*;
        match self {
            Over(threshold) => acc > *threshold,
            Under(threshold) => acc < *threshold,
            Always => true,
        }
    }
}

struct Instruction {
    operation: Operation,
    condition: Condition,
}

impl FromStr for Instruction {
    type Err = ();

    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let value_regex = regex!(r"-?\d+");
        let condition_regex = regex!(r"if acc (<|>) (-?\d+)");

        let value: i64 = value_regex.captures(s).unwrap()[0].parse().unwrap();

        let op = if s.contains(" + ") {
            Operation::Add(value)
        } else if s.contains(" - ") {
            Operation::Sub(value)
        } else {
            return Err(());
        };

        let cond = if let Some(cap) = condition_regex.captures(s) {
            let sign = cap[1].parse::<char>().unwrap();
            let value = cap[2].parse().unwrap();

            if sign == '<' {
                Condition::Under(value)
            } else if sign == '>' {
                Condition::Over(value)
            } else {
                return Err(());
            }
        } else {
            Condition::Always
        };

        Ok(Instruction {
            operation: op,
            condition: cond,
        })
    }
}

impl Instruction {
    fn execute(&self, acc: i64) -> i64 {
        if self.condition.should_execute(acc) {
            self.operation.execute(acc)
        } else {
            acc
        }
    }
}

fn main() {
    let init: i64 = 2026;

    let location =
        BufReader::new(File::open("input.txt").unwrap())
        .lines()
        .filter_map(Result::ok)
        .map(|s: String| Instruction::from_str(&s))
        .filter_map(Result::ok)
        .fold(init, |acc, instr| instr.execute(acc));

    println!("{location}");
}
