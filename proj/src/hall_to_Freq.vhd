-- Calculate the frequency of the Hall signal by counting the period of the pulses. 
-- This value is then passed to the SOC to be further calculated. 

library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;

entity hall_to_Freq is
    Port ( 
        clk     : in std_logic;
        rst     : in std_logic;
        Hall_A  : in std_logic;
        period  : out std_logic_vector(31 downto 0)
    );
end hall_to_Freq;

architecture Behavioral of hall_to_Freq is

signal counter : integer range 0 to 2500000;            -- Asuming lowest frequency calculated will be 50Hz the max counter value will be 2500000

--type StateType is (Initial,FirstRise,Falling,SecondRise);
type StateType is (Initial,FirstRise,Falling);
signal current_state: StateType := Initial;


begin

process(clk, rst)
begin
	if rst = '0' then
		counter       <= 0;
		current_state <= Initial;
		period          <= (others => '0');    
	elsif rising_edge(clk) then
	
		if(current_state = Initial) then
			if Hall_A = '1' then                 -- Detect first rising edge 
				current_state <= FirstRise;
			else
				current_state <= Initial;        -- Stay in Initial state if no rising edge detected
			end if;		
			
		elsif current_state = FirstRise then
		    counter <= counter + 1;              -- Start counter to calculate the frequency value
			if Hall_A = '1' then                 -- Stay in FirstRise while signal is still high
				current_state <= FirstRise;
			else 
				current_state <= Falling;        -- If signal goes low go to Falling state
			end if;
			
		elsif current_state = Falling then	
		    counter <= counter + 1;                                           -- Continue counting
			if Hall_A = '1' then                                              -- Go to FirstRise again to calculate frequency again
			    period          <= std_logic_vector(to_unsigned(counter,32));   -- Assign counter value to frequency  
			    counter       <= 0;                                           -- Reset counter
				current_state <= FirstRise;
			else 
				current_state <= Falling;                                      -- If signal is still low stay in Falling state
			end if;	
			
		else                                      -- Default
			current_state <= current_state;
		end if;
	end if;
end process;

--Divide sclk freq / pulse period count for signal Freq


end Behavioral;
