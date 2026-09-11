
//Individua le intersezioni tra la linea definita da (p0,dir,param0,param1): P(t)=p0+dir*t con param1<=t<=param2
//ritorna il numero di intersezioni individuate e in out_params i valori dei parametri nei punti di intersezione
segment("pm_sdram") int GetLineBoxIntersection(V3 *p0,V3* dir,float param1,float param2,COLLISION_BOX* box,float out_params[2]){
	float tmin = -FLT_MAX, tmax = FLT_MAX;
	int i;
	
	//Calcola i punti iniziali e finali della linea
	V3 p1,p2;
	V3_SumProd(p0,dir,param1,&p1);
	V3_SumProd(p0,dir,param2,&p2);
	
	//Per ogni dimensione
	for(i = 0; i < 3; i++) {
        float segmentStart = (&p1.x)[i];
        float segmentEnd = (&p2.x)[i];
        float boxMin = (&box->pt_min.x)[i];
        float boxMax = (&box->pt_max.x)[i];

        float segmentDir = segmentEnd - segmentStart;

        if (segmentDir == 0.0f) {
        	//Segmento parallelo alla dimensione in analisi, è esterno al box (aggiungo un certo grado di tolleranza)
            if (segmentStart < boxMin+0.001 || segmentStart > boxMax-0.001) {
                return 0;  // Il segmento è parallelo al box e fuori dai suoi limiti
            }
            //segmento interno alla dimensione, analizza le altre dimensioni
        } else {
        	//Segmento non parallelo alla dimensione in analisi
            float invDir = 1.0f / segmentDir;
            float t1 = (boxMin - segmentStart) * invDir;
            float t2 = (boxMax - segmentStart) * invDir;

            if (t1 > t2) {
                float temp = t1;
                t1 = t2;
                t2 = temp;
            }

            tmin = t1 > tmin ? t1 : tmin;
            tmax = t2 < tmax ? t2 : tmax;

            if (tmin > tmax) {
                return 0;  // Nessuna intersezione
            }
        }
    }
    
    int num_int = 0;
    //tmin e tmax sono parametri normalizzati (0;1) riferiti alla lunghezza della linea (param2-param1)
	if(0<=tmin && tmin<=1){
    	// Calcolo dei punti di intersezione
    	if(out_params)
    		out_params[num_int] = param1 + tmin * (param2-param1);
    	num_int++;
	}
	
    if(0<=tmax && tmax<=1){
    	if(out_params)
    		out_params[num_int] = param1 + tmax * (param2-param1);
    	num_int++;
    }
    	
    return num_int;
}


//Controlla se la posizione specificata collide con i box, ritorna true se non collide, false altrimenti
segment("pm_sdram") bool CheckCollisionBox(const V9 *absPos1,const V9 *absPos2,float offx,float offy,float offz,bool setFault){
	int i;
	int collidingBox = 0;
	V3 collisionPoint;
	
	if(!(opt & opt_collision_box) || absPos1==NULL)
		return true;
	
	//Individuo la posizione della punta utensile/accessorio: XY rispetto l'origine macchina
	//Z rispetto piano Z0

	//Calcola la posizione dell'utensile o accessorio corrente valutando offset e preset
	V3 point1;
	point1.x = absPos1->x - offx;
	point1.y = absPos1->y - offy;
	point1.z = offz - absPos1->z;
	
	for(i=0;i<NUM_COLLISION_BOX;i++){
		if(!(collision_box[i].flag & 1))
			continue;
			
		float axis1_angle1 = 0, axis1_angle2 = 0;
		float axis2_angle1 = 0, axis2_angle2 = 0;
		
		V3 rotary_axis1={0};
		V3 rotary_axis2={0};
		
		int ra_index1 = collision_box[i].rotary_axis_index1-1+Aa;
		int ra_index2 = collision_box[i].rotary_axis_index2-1+Aa;
	
		if(Aa<=ra_index1 && ra_index1<=Aw){
			axis1_angle1 = axis1_angle2 = ((float*)absPos1)[ra_index1];
			if(absPos2) axis1_angle2 = ((float*)absPos2)[ra_index1];
			
			switch(ra_index1){
			case Aa:
				rotary_axis1 = V3_Create(0,1,0);
				break;
			case Ab:
				rotary_axis1 = V3_Create(0,0,-1);
				break;
			default:
				//Di default allineo a X
				rotary_axis1 = V3_Create(1,0,0);
				break;
			}
		}	
		
		if(Aa<=ra_index2 && ra_index2<=Aw){
			axis2_angle1 = axis2_angle2 = ((float*)absPos1)[ra_index2];
			if(absPos2) axis2_angle2 = ((float*)absPos2)[ra_index2];
		
			switch(ra_index2){
			case Aa:
				rotary_axis2 = V3_Create(0,1,0);
				break;
			case Ab:
				rotary_axis2 = V3_Create(0,0,-1);
				break;
			default:
				//Di default allineo a X
				rotary_axis2 = V3_Create(1,0,0);
				break;
			}
		}			
		
		if(axis1_angle1 != axis1_angle2 || axis2_angle1 != axis2_angle2){
			//Movimento che mette in rotazione l'asse a cui è vincolato il box corrente!
			//Al momento non so gestire questa cosa se non campionando il movimento e testando
			//i punti intermedi
			V3 deltaXYZ;
			deltaXYZ.x = absPos2->x - absPos1->x;
			deltaXYZ.y = absPos2->y - absPos1->y;
			deltaXYZ.z = absPos2->z - absPos1->z;
			float len = V3_GetNorm(&deltaXYZ);
			
			int j;
			int divs = 3;
			//Campiono la rotazione ogni 5°
			divs = max(divs,(int)(fabs(axis1_angle2-axis1_angle1)/5));
			divs = max(divs,(int)(fabs(axis2_angle2-axis2_angle1)/5));
			
			//Se XYZ variano, campiono ogni 1 mm
			divs = max(divs,(int)(fabs(len)/1));
			
			V9 checkPoint;
			V9 delta = V9_CreateDifference(absPos2,absPos1);
			
			for(j=0;j<divs;j++){
				float f = ((float)j)/(divs-1);
				
				V9_SumProd(absPos1,&delta,f,&checkPoint);

				if(!CheckCollisionBox(&checkPoint,NULL,offx,offy,offz,setFault))
					return false;
			}
			//Nessuna collisione
			continue;
		}
		//else
	
		//Se arriva qui allora non c'è movimento nell'asse vincolato ai box
		//o il box corrente non è vincolato, analizza la linea che congiunge i punti
		//o il punto iniziale se un solo punto è passato alla funzione
	
		V3 rel_point1 = point1;

		//Converte le coordinate del punto di origine della retta rispetto l'origine del box
		if(collision_box[i].origin_index>0){
			int j = collision_box[i].origin_index-1;
			rel_point1.x-=G54[j].xpos;
			rel_point1.y-=G54[j].ypos;
			rel_point1.z-=G54[j].hpos;
		}

		//Se il box è vincolato ad un asse rotativo, ruota il punto l'intersezione con il box non ruotato
		if(axis2_angle1!=0)
			V3_Rotate(&rel_point1,&rotary_axis2,-Deg2Rad(axis2_angle1));
		if(axis1_angle1!=0)
			V3_Rotate(&rel_point1,&rotary_axis1,-Deg2Rad(axis1_angle1));

		
		if(absPos2==NULL){
			//Verifica collisione di absPos1

			//Verifica se il punto iniziale è interno a box
			if(rel_point1.x < collision_box[i].pt_min.x) continue;
			if(rel_point1.x > collision_box[i].pt_max.x) continue;
			if(rel_point1.y < collision_box[i].pt_min.y) continue;
			if(rel_point1.y > collision_box[i].pt_max.y) continue;
			if(rel_point1.z < collision_box[i].pt_min.z) continue;
			if(rel_point1.z > collision_box[i].pt_max.z) continue;
		
			collisionPoint = rel_point1;
			
			//Se ha ruotato, ottiene la posizione corretta dell'intersezione
			if(axis1_angle1!=0)
				V3_Rotate(&collisionPoint,&rotary_axis1,Deg2Rad(axis1_angle1));
			if(axis2_angle1!=0)
				V3_Rotate(&collisionPoint,&rotary_axis2,Deg2Rad(axis2_angle1));
	
			collidingBox = i+1;
		}
		else{
			//Sono specificati due punti ==> verifica intersezione con la linea che li congiunge.
			//In ogni caso se arriva qui so che il movimento lineare non modifica la posizione
			//degli assi di rotazione ==> gli angoli degli assi di rotazione del secondo punto
			//sono uguali a quelli del primo!!!
			
			V3 point2;
			point2.x = absPos2->x - offx;
			point2.y = absPos2->y - offy;
			point2.z = offz - absPos2->z;

			V3 rel_point2 = point2;

			//Converte le coordinate del punto di origine della retta rispetto l'origine del box
			if(collision_box[i].origin_index>0){
				int j = collision_box[i].origin_index-1;
				rel_point2.x-=G54[j].xpos;
				rel_point2.y-=G54[j].ypos;
				rel_point2.z-=G54[j].hpos;
			}

			//Non c'è movimento dell'asse vincolato al box (o box non vincolato)

			//Posiziona all'angolo, se necessario
			if(axis2_angle1!=0)
				V3_Rotate(&rel_point2,&rotary_axis2,-Deg2Rad(axis2_angle1));
			if(axis1_angle1!=0)
				V3_Rotate(&rel_point2,&rotary_axis1,-Deg2Rad(axis1_angle1));
		
		
			V3 line_p=rel_point1;
			V3 line_dir=V3_CreateDifference(&rel_point2,&rel_point1);
		

			float len = V3_GetNorm(&line_dir);
			V3_Divide(&line_dir,len,&line_dir);

			//Ricerca le intersezioni tra la linea e il box, la funzione ritorna sempre i parametri di intersezione crescenti
			float inter_params[2];
			int ninters = GetLineBoxIntersection(&line_p,&line_dir,0,len,&collision_box[i],inter_params);
			//Se non trova intersezioni, continua con il prossimo box
			if(ninters<=0) continue;
		
			//Trovate intersezioni interne alla linea, calcola la posizione
			V3_SumProd(&line_p,&line_dir,inter_params[0],&collisionPoint);
		
			//Se ha ruotato, ottiene la posizione corretta dell'intersezione
			if(axis1_angle1!=0)
				V3_Rotate(&collisionPoint,&rotary_axis1,Deg2Rad(axis1_angle1));
			if(axis2_angle1!=0)
				V3_Rotate(&collisionPoint,&rotary_axis2,Deg2Rad(axis2_angle1));
				
			collidingBox = i+1;
		}
			
		if(collidingBox!=0 && setFault){
			char num[3]={0};
			snprintf(num,3,"%02d",i+1);
			strncpy((msg_testi[msg_alm_collision-1])[lng]+14,num,2);
			snprintf((msg_testi[msg_alm_collision-1])[lng]+25,32-25,"%d",nro_riga_iso);
			Fault = msg_alm_collision;
			status &= clear_stato_run;
			request = rq_pause;
			//Segnalazione dettagliata a Skipper
			char riga[256]={0}; 
			if(GetIsoLine(riga,255,riga_corrente)) strcat(riga," ");
			WriteHostMessage("\\war=The command %sat line %d intersect collisionBox[%d] at (%.3f;%.3f;%.3f)\r",
				riga,
				nro_riga_iso,
				i+1,
				collisionPoint.x,
				collisionPoint.y,
				collisionPoint.z);
				
			return false;
		}
		
		
		if(collidingBox) 
			//Interno al box
			return false;
	}
	
	//Nessuna collisione
	return true;
}


		
//Calcola i limiti di movimento dalla posizione corrente per l'asse specificato e considerando gli offset e preset indicati
//Ritorna FALSE se nessun limite è attivo, true altrimenti
//lim_inf e lim_sup riportano in caso di true i valori dei limiti inferiori e superiori rispetto la posizione corrente
//Se la posizione corrente è già interna ad un limite ==> ritorna lim_sup<=lim_inf
segment("pm_sdram") bool CalcolaLimitiMovimento(int axis,float offx,float offy,float offz,float *lim_inf,float *lim_sup){
	//Se L'asse non ha limiti impostati esce direttamente
	if(!Vx[axis].lim){
		*lim_inf = *lim_sup = 0;
		return false;
	}
	
	int i;
	bool limite_attivo = false;
	
	//Inizializza i limiti a quelli impostati per l'asse
	if(Vx[axis].Cfq>0){
		*lim_inf = Vx[axis].Li;
		*lim_sup = Vx[axis].Ls;
	}
	else{
		*lim_inf = -Vx[axis].Ls;
		*lim_sup = -Vx[axis].Li;
	}
		
	/*
	//Cerca il primo limite movimento attivo
	for(i=0;i<NUM_LIMITI_MOVIMENTO;i++)
		if(limiti_movimento[i].enabled) break;
		
	//Verifica i limiti movimento
	if(i<NUM_LIMITI_MOVIMENTO){
	
		for(i=0;i<NUM_LIMITI_MOVIMENTO;i++){
			if(!limiti_movimento[i].enabled) continue;
			if(limiti_movimento[i].range_min[axis]==limiti_movimento[i].range_max[axis]) continue;
			
			//Il limite corrente definisce una limitazione all'asse, verifica se interno al volume
			int verifica_limite = 1;
			
			int a;
			for(a=0;a<9;a++){
				
				if(a==axis) continue;
				
				if(!VxAbi(a)) continue;
				if(limiti_movimento[i].range_min[a]==limiti_movimento[i].range_max[a]) continue;
				
				float pos = (float)Vx[a].Cpos * Vx[a].Fix + ((float)Vx[a].Ngiri * Vx[a].Pv);
				
				if(pos<=limiti_movimento[i].range_min[a] || pos>=limiti_movimento[i].range_max[a]){
					//Fuori range per l'asse corrente, il limite non si applica!
					verifica_limite = -1;
					break;
				}
			}
			
			if(verifica_limite==1){
				//Limite valido!
				if(limiti_movimento[i].range_min[axis]<*lim_sup && limiti_movimento[i].range_max[axis]>*lim_sup){
					//[----------|XXXXXXX]XXXXXXX|
					*lim_sup = limiti_movimento[i].range_min[axis];
					limite_attivo = true;
				}
				if(limiti_movimento[i].range_min[axis]<*lim_inf && limiti_movimento[i].range_max[axis]>*lim_inf){
					//|XXXXXXX[XXXXXXX|----------]
					*lim_inf = limiti_movimento[i].range_max[axis];
					limite_attivo = true;
				}
				if(*lim_inf<limiti_movimento[i].range_min[axis] && limiti_movimento[i].range_max[axis]< *lim_sup){
					//[-----|XXXXXXXXX|-----]
					//Identifico in quale parte si trova l'asse
					float pos = (float)Vx[axis].Cpos * Vx[axis].Fix + ((float)Vx[axis].Ngiri * Vx[axis].Pv);
					if(pos<limiti_movimento[i].range_min[axis]){
						*lim_sup = limiti_movimento[i].range_min[axis];
						limite_attivo = true;
					}
					else if(pos>limiti_movimento[i].range_max[axis]){
						*lim_inf = limiti_movimento[i].range_max[axis];
						limite_attivo = true;
					}
				}
			}
		}
	}*/
	
	//Verifica i collision box-------------------------------------------------------------------------.
	
	if(opt & opt_collision_box){
		bool axis_is_rotary = false;
		
		float loc_lim_inf = -FLT_MAX;
		float loc_lim_sup = FLT_MAX;
		bool loc_lim_found = false;
			
		//Verifica se l'asse in movimentazione è un asse di rotazione a cui almeno un box attivo è vincolato
		for(i=0;i<NUM_COLLISION_BOX;i++){
			if(!(collision_box[i].flag & 1)) continue;
			int index = collision_box[i].rotary_axis_index1-1+Aa;
			if(axis == index){
				axis_is_rotary = true;
				break;
			}
			index = collision_box[i].rotary_axis_index2-1+Aa;
			if(axis == index){
				axis_is_rotary = true;
				break;
			}
		}
		
		if(axis == Ax||axis == Ay||axis == Az||axis_is_rotary){
				
			for(i=0;i<NUM_COLLISION_BOX;i++)
				if(collision_box[i].flag & 1) break;
			
			//Individuo la posizione della punta utensile/accessorio: XY rispetto l'origine macchina
			//Z rispetto piano Z0
		
			V3 cur_point_mac;
			cur_point_mac.x = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
			cur_point_mac.y = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
			cur_point_mac.z = (float)Vx[Az].Cpos * Vx[Az].Fix;
		
			//Calcola la posizione dell'utensile o accessorio corrente valutando offset e preset
			V3 cur_point = cur_point_mac;
			cur_point.x -=offx;
			cur_point.y -=offy;
			float preset = offz;
			if(preset == 0){
				if (cgm == TGM_ATC)
					preset=Mag_Utensili[ntc].preset;
				else if(cgm == TGM_MULTI || cgm == TGM_MULTI_PNEU){
					int i = nts-1;
					if(i<0 || i>2) i=0;
					preset = MMandrino[i].preset;
				}
				else if(cgm == TGM_MONO)
					preset = zpi;
			}
			cur_point.z = preset-(float)Vx[Az].Cpos * Vx[Az].Fix;
						
			//Verifica i collision box
			for(;i<NUM_COLLISION_BOX;i++){
				//Box attivo?
				if(!(collision_box[i].flag & 1))
					continue;
				
				float angle1 = 0;
				float angle2 = 0;
				float angle = 0;
				
				V3 rotary_axis1={0};
				V3 rotary_axis2={0};
				
				int ra_index1 = collision_box[i].rotary_axis_index1-1+Aa;
				int ra_index2 = collision_box[i].rotary_axis_index2-1+Aa;
				
				if(Aa<=ra_index1 && ra_index1<=Aw){
					angle1 = (float)Vx[ra_index1].Cpos * Vx[ra_index1].Fix + ((float)Vx[ra_index1].Ngiri * Vx[ra_index1].Pv);
					switch(ra_index1){
					case Aa:
						rotary_axis1 = V3_Create(0,1,0);
						break;
					case Ab:
						rotary_axis1 = V3_Create(0,0,-1);
						break;
					default:
						//Di default allineo a X
						rotary_axis1 = V3_Create(1,0,0);
						break;
					}
				}
				
				if(Aa<=ra_index2 && ra_index2<=Aw){
					angle2 = (float)Vx[ra_index2].Cpos * Vx[ra_index2].Fix + ((float)Vx[ra_index2].Ngiri * Vx[ra_index2].Pv);
					switch(ra_index2){
					case Aa:
						rotary_axis2 = V3_Create(0,1,0);
						break;
					case Ab:
						rotary_axis2 = V3_Create(0,0,-1);
						break;
					default:
						//Di default allineo a X
						rotary_axis2 = V3_Create(1,0,0);
						break;
					}
				}
				
				
				if(ra_index1 == axis)
					angle = angle1;
				else if(ra_index2 == axis)
					angle = angle2;
				
				if(axis_is_rotary){
										
					V9 pos;
					V9_GetPosAssi(&pos,0);
					
					if(!CheckCollisionBox(&pos,NULL,offx,offy,preset,false)){
						//Collide, blocca movimento
						*lim_inf=angle;
						*lim_sup=angle;
						return true;
					}
						
					//Posizione corrente valida, cerca limite inferiore
					float start_angle = Vx[axis].Li;
					float end_angle = Vx[axis].Ls;
					
					if(start_angle == end_angle){
						//Asse illimitato, testa -180° dalla posizione corrente a +180° dalla posizione corrente
						start_angle = angle-180;
						end_angle = angle+180;
					}
					else{
						//Limita eventualmente il range di ricerca se il dominio dell'asse è maggiore di 360°
						if(start_angle<angle-180)
							start_angle = angle-180;
						if(end_angle>angle+180)
							end_angle = angle+180;
					}
					

					int j;
					int divs = 3;
					
					//Ricerca limite inferiore
					divs = max(divs,(int)(fabs(angle-start_angle)/1.));
					V9 checkPoint = pos;	
					for(j=1;j<=divs;j++){
						float f = 1.-((float)j)/divs;
						float test_angle = start_angle + (angle-start_angle)*f;
						
						((float*)&checkPoint)[axis] = test_angle;
						
						if(!CheckCollisionBox(&checkPoint,NULL,offx,offy,preset,false)){
							//Trovata collisione inferiore
							if(!loc_lim_found || loc_lim_inf<test_angle){
								loc_lim_inf=test_angle;
								loc_lim_found=true;
								break;
							}
						}
					}
					
					//Ricerca limite superiore
					divs = 3;
					divs = max(divs,(int)(fabs(end_angle-angle)/1.));
					
					for(j=1;j<=divs;j++){
						float f = ((float)j)/divs;
						float test_angle = angle + (end_angle-angle)*f;
						
						((float*)&checkPoint)[axis] = test_angle;
						
						if(!CheckCollisionBox(&checkPoint,NULL,offx,offy,preset,false)){
							//Trovata collisione superiore
							if(!loc_lim_found || loc_lim_sup>test_angle){
								loc_lim_sup=test_angle;
								loc_lim_found=true;
								break;
							}
						}
					}
					continue;
				}
				
				//L'asse in analisi non è un asse di rotazione vincolato ad un box ==> X Y o Z, continua l'analisi come intersezione di rette

				//Costruisce una retta definita da versore e origine a rappresentazione del dominio
				//di movimento dell'asse corrente
				V3 line_dir={0},line_p={0};
				line_p = cur_point;
				(&line_dir.x)[axis] = 1;
		
				//Converte le coordinate del punto di origine della retta rispetto l'origine del box
				if(collision_box[i].origin_index>0){
					int j = collision_box[i].origin_index-1;
					line_p.x-=G54[j].xpos;
					line_p.y-=G54[j].ypos;
					line_p.z-=G54[j].hpos;
				}
		
				//Se il box è vincolato ad un asse rotativo, ruota la retta per effettuare l'intersezione con il box non ruotato
		
				if(angle2!=0){
					V3_Rotate(&line_dir,&rotary_axis2,-Deg2Rad(angle2));
					V3_Rotate(&line_p,&rotary_axis2,-Deg2Rad(angle2));
				}
				if(angle1!=0){
					V3_Rotate(&line_dir,&rotary_axis1,-Deg2Rad(angle1));
					V3_Rotate(&line_p,&rotary_axis1,-Deg2Rad(angle1));
				}
				
				//Ricerca le intersezioni tra la linea e il box, la funzione ritorna sempre i parametri di intersezione crescenti
				float inter_params[2];
				int ninters = GetLineBoxIntersection(&line_p,&line_dir,-1000,1000,&collision_box[i],inter_params);
				//Se non trova intersezioni, continua con il prossimo box
				if(ninters<=0) continue;
		
				//Trovate intersezioni, calcola i punti di intersezione a partire dai parametri
				V3 p1,p2;
				V3_SumProd(&line_p,&line_dir,inter_params[0],&p1);
				V3_SumProd(&line_p,&line_dir,inter_params[1],&p2);
		
				//Se era stata applicata la rotazione, ruota in senso opposto per ritornare nel sistema di riferimento corretto
				if(angle1!=0){
					V3_Rotate(&p1,&rotary_axis1,Deg2Rad(angle1));
					V3_Rotate(&p2,&rotary_axis1,Deg2Rad(angle1));
				}
				if(angle2!=0){
					V3_Rotate(&p1,&rotary_axis2,Deg2Rad(angle2));
					V3_Rotate(&p2,&rotary_axis2,Deg2Rad(angle2));
				}
				
				//Ritrasforma le coordinate: XY rispetto all'origine macchina, Z rispetto piano Z0
				if(collision_box[i].origin_index>0){
					int j = collision_box[i].origin_index-1;
					p1.x+=G54[j].xpos;
					p1.y+=G54[j].ypos;
					p1.z+=G54[j].hpos;
					
					p2.x+=G54[j].xpos;
					p2.y+=G54[j].ypos;
					p2.z+=G54[j].hpos;
				}
		
				//Riottiene le coordinate macchina
				p1.x +=jog_ox;
				p1.y +=jog_oy;
				p1.z = preset-p1.z;
		
				p2.x +=jog_ox;
				p2.y +=jog_oy;
				p2.z = preset-p2.z;

				//Ora p1 e p2 dovrebbero variare solo per la coordinata di axis!
				float int_point_axis1 = (&p1.x)[axis];
				float int_point_axis2 = (&p2.x)[axis];
		
				//Valuta come si colloca l'intervallo di intersezione rispetto alla posizione corrente, quindi aggiorna i limiti
				if(int_point_axis1>int_point_axis2){
					float tmp=int_point_axis1;
					int_point_axis1=int_point_axis2;
					int_point_axis2=tmp;
				}
		
				float cur_point_axis = (&cur_point_mac.x)[axis];
		
				if(int_point_axis2<=cur_point_axis+0.001){
					//Box tutto più in basso rispetto alla posizione corrente
					//Aggiorna limite inferiore
					if(!loc_lim_found || loc_lim_inf<int_point_axis2){
						loc_lim_inf=int_point_axis2;
						loc_lim_found=true;
					}					
				}
				else if(int_point_axis1>cur_point_axis-0.001){
					//Box tutto più in alto rispetto alla posizione corrente
					//Aggiorna limite superiore	
					if(!loc_lim_found || loc_lim_sup>int_point_axis1){
						loc_lim_sup=int_point_axis1;
						loc_lim_found=true;
					}				
				}
				else{
					//Box a cavallo della posizione corrente, già in potenziale collisione!
					if(axis==Az){
						//Se l'asse corrente è Z ==> consento solo il sollevamento
						loc_lim_inf=0;
						loc_lim_sup=cur_point_axis;
					}
					else{
						//Se l'asse corrente è un altro ==> blocco tutto impostando i limiti coincidenti alla posizione corrente
						loc_lim_sup=cur_point_axis;
						loc_lim_inf=cur_point_axis;
					}
					loc_lim_found=true;
				}
			
			}//ciclo box
		}//controllo collision box
		
		//Aggiorna i limiti
		if(loc_lim_found){
			
			if(!limite_attivo || loc_lim_inf>*lim_inf)
				*lim_inf = loc_lim_inf;
				
			if(!limite_attivo || loc_lim_sup>*lim_sup)
				*lim_sup = loc_lim_sup;	
				
			limite_attivo=true;
		}
	}//se deve controllare collision box

		
	//Elabora l'uscita se l'asse è Y (Coefficiente quadrante<0)	
	if(limite_attivo){
		if(Vx[axis].Cfq<0){
			float tmp = *lim_inf;
			*lim_inf = -*lim_sup;
			*lim_sup = -tmp;
		}
	}
	
	return limite_attivo;
}


//Verifica di una posizione 9 assi rispetto ai limiti
segment("pm_sdram") bool VerificaLimitiPosizione(V9 *pt){
	
	return true;
	
	/*
	
	//Se non ci sono limiti esce direttamente
	if(!limiti_movimento[0].enabled) return true;
	
	int i;
	float * pta = (float*)pt;
	
	//Per ogni limite verifica se la posizione corrente è interna al range definito
	//per fare questo verifica per ogni range asse definito dal limite se la posizione
	//corrente di quell'asse è interna al range stesso. Affinchè vi sia una condizione di fuori
	//limite tutti gli assi devono essere all'interno dei range
	for(i=0;i<NUM_LIMITI_MOVIMENTO;i++){
		if(!limiti_movimento[i].enabled) continue;
		int a;
		int collisioni = 0;
		
		//Per ogni asse
		for(a=0;a<9;a++){
			//Se l'asse non è presente passa
			if(!VxAbi(a)) continue;
			//Se non vi è limite per l'asse corrente, passa
			if(limiti_movimento[i].range_min[a]==limiti_movimento[i].range_max[a]) continue;
			//Se la posizione corrente non rientra nel limite corrente allora questo non si applica
			if(pta[a]<=limiti_movimento[i].range_min[a] || pta[a]>=limiti_movimento[i].range_max[a]){
				collisioni=-1;
				break;
			}
			//Altrimenti la posizione corrente è fuori limite per l'asse corrente
			collisioni=1;
		}
		//Se la posizione corrente è fuori limite per tutti gli assi ==> genera un allarme di fuori limite
		if(collisioni>0){
			char num[3]={0};
			snprintf(num,3,"%02d",i+1);
			strncpy((msg_testi[msg_alm_fuori_limite2-1])[lng]+14,num,2);
			snprintf((msg_testi[msg_alm_fuori_limite2-1])[lng]+25,32-25,"%d",nro_riga_iso);
			Fault = msg_alm_fuori_limite2;
			status &= clear_stato_run;
			request = rq_pause;
			//Segnalazione dettagliata a Skipper
			char riga[256]={0}; 
			if(GetIsoLine(riga,255,riga_corrente)) strcat(riga," ");
			WriteHostMessage("\\war=The command %sat line %d violates the additional limit n.%2d\r",riga,nro_riga_iso,i+1);
			return false;
		}
	}
	return true;
	*/
}

//Verifica un movimento lineare assoluto
segment("pm_sdram") bool VerificaLimitiSegment(V9 *pt1,V9 *pt2){
/*
	if(limiti_movimento[0].enabled){
		//Verifica direttamente punti iniziali e finali, setta fault in caso di limite superato
		if(!VerificaLimitiPosizione(pt1))
			return false;
		if(!VerificaLimitiPosizione(pt2))
			return false;
		//Entrambi i punti sono esterni ai volumi limite, verifica se il movimento
		//attraversa un area limite
		//TODO
	}
*/

	//Verifica box collisione
	if(opt & opt_collision_box){
		if(!CheckCollisionBox(pt1,pt2,E_xpo,E_ypo,E_zpi,true))
			return false;
	}
	
	return true;
}

//Verifica un movimento circolare assoluto
segment("pm_sdram") bool VerificaLimitiCircle(V9 *pt1,V9 *pt2,V3* center,float radius,int plane,float Angi,float Angf){
	
	//Esce subito se non ci sono limiti da verificare
	if(!(opt & opt_collision_box))// && !limiti_movimento[0].enabled)
		return true;
	
	int num_sudd = 1;
	//Imposta errore cordale di 0.1mm
	const float cordal_error = 0.1;
	float delta_angle = 2*acos((radius-cordal_error)/radius);
	if(delta_angle)
		num_sudd = fabs(fabs(Angf-Angi)/delta_angle);
		
	num_sudd=max(num_sudd,1);
	num_sudd=min(num_sudd,100);
	
	V9 vdelta;
	V9 vabs1, vabs2;
	
	vabs1 = *pt1;
	
	if(num_sudd>1){
	    float deltaAng = (Angf-Angi) / num_sudd;
		int n;
		
		V9_Difference(pt2,pt1,&vdelta);
		V9_Division(&vdelta,(float)num_sudd,&vdelta);
		
	
		for(n=1; n<num_sudd; n++) {
		
			V9_SumProd(pt1,&vdelta,(float)n,&vabs2);
			float Angc = Angi + deltaAng * n;
		
			switch (Piano_lavoro) {
			case 17:
				//Interpolazione sul piano XY
				vabs2.x = center->x + (radius * cos((double)Angc));
				vabs2.y = center->y + (radius * sin((double)Angc));
			    break;
			case 18:
				//Interpolazione sul piano XZ
				vabs2.x = center->x + (radius * cos((double)Angc));
				vabs2.z = center->z + (radius * sin((double)Angc));
			    break;
			case 19:
			    //Interpolazione sul piano YZ
			    vabs2.y = center->y + (radius * cos((double)Angc));
				vabs2.z = center->z + (radius * sin((double)Angc));
			    break;
			}

			if(!VerificaLimitiSegment(&vabs1,&vabs2))
				return false;
		
			vabs1 = vabs2;	
		}	
	}
	
	//Segmento finale
	if(!VerificaLimitiSegment(&vabs1,pt2))
		return false;
	
	return true;
}
