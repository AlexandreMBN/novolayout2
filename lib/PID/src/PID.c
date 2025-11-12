#include "PID.h"   
#include "stdint.h"   

void pid_zeroize(PID* pid) {
	// set prev and integrated error to zero
	//pid->prev_error = 0;
	pid->int_error = 0;
}

void pid_set(PID* pid, double Pg, double Ig, double Dg, double Wg)
{
	pid->proportional_gain	= Pg;
	pid->integral_gain		= Ig;
	pid->derivative_gain	= Dg;
	pid->windup_guard		= Wg;
}

double pid_update(PID* pid, double curr_error, double dt) {
	double diff;
	double p_term;
	double i_term;
	double d_term;
	
	// integration with windup guarding
	pid->int_error += (curr_error * dt);
	if (pid->int_error < -(pid->windup_guard))
	{
	pid->int_error = -(pid->windup_guard);
	}
	else if (pid->int_error > pid->windup_guard)
	{
	pid->int_error = pid->windup_guard;
	}
	// differentiation
	diff = ((curr_error - pid->prev_error) / dt);

	// scaling
	p_term = (pid->proportional_gain * curr_error);
	i_term = (pid->integral_gain     * pid->int_error);
	d_term = (pid->derivative_gain   * diff);

	// summation of terms
	pid->control = p_term + i_term + d_term;

	// save current error as previous error for next iteration
	pid->prev_error = curr_error;
	
	return pid->control;
}